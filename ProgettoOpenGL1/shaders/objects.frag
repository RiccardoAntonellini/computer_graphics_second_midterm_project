#version 330 core

// Deve coincidere con kMaxLights in Renderer.h.
#define MAX_LIGHTS 4

// ============================================================
// 1. DATI INTERPOLATI DAL VERTEX SHADER
// ============================================================

in vec4 vertexColor;
in vec2 vUV;
in vec3 vNormal;
in vec3 vWorldPosition;
in vec3 vGouraudDiffuse;
in vec3 vGouraudSpecular;

out vec4 FragColor;


// ============================================================
// 2. MATERIALE E TEXTURE
// ============================================================

uniform vec3 uObjectColor;
uniform int uUseUniformColor;
uniform vec3 uDiffuseColor;
uniform vec3 uSpecularColor;
uniform float uShininess;

uniform int uUseTexture;
uniform sampler2D uDiffuseTexture;
uniform vec2 uUvTiling;

// Normal map e animazione (usate solo da materiali come il mare).
uniform int uUseNormalMap;
uniform sampler2D uNormalTexture;
uniform float uNormalStrength;
uniform vec2 uUvScroll;     // unita' di tiling al secondo
uniform float uTime;        // secondi


// ============================================================
// 3. ILLUMINAZIONE
// ============================================================

struct Light {
    vec3 position;
    vec3 color;
};

uniform Light uLights[MAX_LIGHTS];
uniform int uLightCount;
uniform vec3 uAmbient;
uniform vec3 uCameraPosition;

uniform int uLighting;
uniform int uShadingMode;     // 0 Flat, 1 Gouraud, 2 Phong
uniform int uSpecularModel;   // 0 Phong, 1 Blinn-Phong


// Somma i contributi di tutte le luci attive.
// ATTENZIONE: la stessa funzione e' presente in objects.vert.
// N: normale unitaria (mondo), P: posizione (mondo).
void computeLighting(vec3 N, vec3 P, out vec3 diffuse, out vec3 specular)
{
    vec3 V = normalize(uCameraPosition - P);
    float shininess = max(uShininess, 1.0);

    diffuse = uAmbient;
    specular = vec3(0.0);

    for (int i = 0; i < uLightCount; ++i)
    {
        vec3 L = normalize(uLights[i].position - P);
        float lambert = max(dot(N, L), 0.0);
        diffuse += uLights[i].color * lambert;

        if (lambert > 0.0)
        {
            float s;
            if (uSpecularModel == 1)
            {
                vec3 H = normalize(L + V);
                s = pow(max(dot(N, H), 0.0), shininess);
            }
            else
            {
                vec3 R = reflect(-L, N);
                s = pow(max(dot(R, V), 0.0), shininess);
            }
            specular += uLights[i].color * s;
        }
    }
}


// Normal mapping: restituisce la normale (mondo) perturbata dal rilievo.
// N: normale geometrica interpolata e normalizzata.
vec3 perturbNormal(vec3 N)
{
    // Due strati dello stesso rilievo: scala e direzione di scorrimento diverse
    // fanno cadere la ripetizione della texture in punti sempre diversi.
    vec2 uvA = vUV * uUvTiling + uUvScroll * uTime;
    vec2 uvB = vUV * uUvTiling * 0.63 - uUvScroll.yx * 0.7 * uTime + vec2(0.37, 0.11);

    // La normal map codifica la pendenza in [0,1]: si riporta in [-1,1].
    vec2 slopeA = texture(uNormalTexture, uvA).xy * 2.0 - 1.0;
    vec2 slopeB = texture(uNormalTexture, uvB).xy * 2.0 - 1.0;

    // Normale nello spazio tangente (z = "su" rispetto alla superficie).
    vec3 nTangent = normalize(vec3((slopeA + slopeB) * uNormalStrength, 1.0));

    // Frame tangente (T, B, N) ricavato dalle derivate di posizione e UV,
    // senza bisogno di tangenti nei vertici (metodo di Schuler).
    vec3 dp1 = dFdx(vWorldPosition);
    vec3 dp2 = dFdy(vWorldPosition);
    vec2 duv1 = dFdx(vUV);
    vec2 duv2 = dFdy(vUV);
    vec3 dp2perp = cross(dp2, N);
    vec3 dp1perp = cross(N, dp1);
    vec3 T = dp2perp * duv1.x + dp1perp * duv2.x;
    vec3 B = dp2perp * duv1.y + dp1perp * duv2.y;
    float invMax = inversesqrt(max(max(dot(T, T), dot(B, B)), 1e-12));

    // Dallo spazio tangente al mondo.
    return normalize(mat3(T * invMax, B * invMax, N) * nTangent);
}


void main()
{
    // A. Colore di base: uniforme oppure interpolato dai vertici,
    //    modulato dal colore diffuso del materiale.
    vec4 base = (uUseUniformColor != 0)
        ? vec4(uObjectColor, vertexColor.a)
        : vertexColor;
    base.rgb *= uDiffuseColor;

    // B. Texture con ripetizione (tiling) e scorrimento delle coordinate UV.
    if (uUseTexture != 0)
        base *= texture(uDiffuseTexture, vUV * uUvTiling + uUvScroll * uTime);

    // C. Materiale non illuminato.
    if (uLighting == 0)
    {
        FragColor = base;
        return;
    }

    vec3 diffuse;
    vec3 specular;

    if (uShadingMode == 1)
    {
        // GOURAUD: contributi calcolati ai vertici e interpolati.
        diffuse = vGouraudDiffuse;
        specular = vGouraudSpecular;
    }
    else
    {
        // PHONG: normale interpolata e rinormalizzata.
        vec3 N = normalize(vNormal);

        if (uShadingMode == 0)
        {
            // FLAT: normale di faccia dalle derivate della posizione mondo.
            // L'illuminazione resta per frammento, ma con normale costante
            // su tutto il triangolo. La normal map non si applica.
            N = normalize(cross(dFdx(vWorldPosition), dFdy(vWorldPosition)));
            if (dot(N, normalize(vNormal)) < 0.0)
                N = -N;
        }
        else if (uUseNormalMap != 0)
        {
            // PHONG + normal map: la normale e' perturbata per frammento.
            N = perturbNormal(N);
        }

        computeLighting(N, vWorldPosition, diffuse, specular);
        specular *= uSpecularColor;
    }

    // D. Colore finale: il materiale moltiplica ambiente e diffuso,
    //    lo speculare e' aggiunto.
    FragColor = vec4(base.rgb * diffuse + specular, base.a);
}
