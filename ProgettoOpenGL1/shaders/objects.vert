#version 330 core

// Deve coincidere con kMaxLights in Renderer.h.
#define MAX_LIGHTS 4

// ============================================================
// 1. ATTRIBUTI DEI VERTICI
// ============================================================

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec4 aColor;
layout(location = 2) in vec3 aNormal;
layout(location = 3) in vec2 aTexCoord;


// ============================================================
// 2. TRASFORMAZIONI
// ============================================================

uniform mat4 uModel;         // locale -> mondo
uniform mat4 uView;          // mondo -> camera
uniform mat4 uProjection;    // camera -> clip
uniform mat3 uNormalMatrix;  // transpose(inverse(mat3(uModel))), calcolata su CPU


// ============================================================
// 3. ILLUMINAZIONE E MATERIALE
// ============================================================

struct Light {
    vec3 position;  // coordinate mondo
    vec3 color;     // colore * intensita'
};

uniform Light uLights[MAX_LIGHTS];
uniform int uLightCount;
uniform vec3 uAmbient;
uniform vec3 uCameraPosition;

uniform int uLighting;
uniform int uShadingMode;     // 0 Flat, 1 Gouraud, 2 Phong
uniform int uSpecularModel;   // 0 Phong, 1 Blinn-Phong
uniform vec3 uSpecularColor;
uniform float uShininess;


// ============================================================
// 4. USCITE VERSO IL FRAGMENT SHADER
// ============================================================

out vec4 vertexColor;
out vec2 vUV;
out vec3 vNormal;
out vec3 vWorldPosition;

// Contributi calcolati al vertice (usati solo in modalita' Gouraud).
out vec3 vGouraudDiffuse;   // ambiente + diffuso
out vec3 vGouraudSpecular;  // speculare, gia' moltiplicato per il colore del materiale


// Somma i contributi di tutte le luci attive.
// ATTENZIONE: la stessa funzione e' presente in objects.frag.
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
                // Blinn-Phong: vettore a meta' tra luce e osservatore.
                vec3 H = normalize(L + V);
                s = pow(max(dot(N, H), 0.0), shininess);
            }
            else
            {
                // Phong: riflessione ideale contro direzione dell'osservatore.
                vec3 R = reflect(-L, N);
                s = pow(max(dot(R, V), 0.0), shininess);
            }
            specular += uLights[i].color * s;
        }
    }
}


void main()
{
    vec4 world = uModel * vec4(aPosition, 1.0);
    gl_Position = uProjection * uView * world;

    vWorldPosition = world.xyz;
    vertexColor = aColor;
    vUV = aTexCoord;

    // Con scale non uniformi la normale resta perpendicolare grazie alla normal matrix.
    vec3 N = normalize(uNormalMatrix * aNormal);
    vNormal = N;

    vGouraudDiffuse = vec3(1.0);
    vGouraudSpecular = vec3(0.0);

    if (uShadingMode == 1 && uLighting != 0)
    {
        vec3 diffuse;
        vec3 specular;
        computeLighting(N, world.xyz, diffuse, specular);
        vGouraudDiffuse = diffuse;
        vGouraudSpecular = uSpecularColor * specular;
    }
}
