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


void main()
{
    // A. Colore di base: uniforme oppure interpolato dai vertici,
    //    modulato dal colore diffuso del materiale.
    vec4 base = (uUseUniformColor != 0)
        ? vec4(uObjectColor, vertexColor.a)
        : vertexColor;
    base.rgb *= uDiffuseColor;

    // B. Texture con ripetizione (tiling) delle coordinate UV.
    if (uUseTexture != 0)
        base *= texture(uDiffuseTexture, vUV * uUvTiling);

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
            // su tutto il triangolo.
            N = normalize(cross(dFdx(vWorldPosition), dFdy(vWorldPosition)));
            if (dot(N, normalize(vNormal)) < 0.0)
                N = -N;
        }

        computeLighting(N, vWorldPosition, diffuse, specular);
        specular *= uSpecularColor;
    }

    // D. Colore finale: il materiale moltiplica ambiente e diffuso,
    //    lo speculare e' aggiunto.
    FragColor = vec4(base.rgb * diffuse + specular, base.a);
}
