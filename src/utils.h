#pragma once
#include "raylib.h"
#include <vector>
#include <variant>
#include <unordered_map>
#include "imgui.h"
#include "ImGuizmo.h"

class ShaderManager;//forward declaration
class ManagerMateriel;//idem
class ManagerModele;//idem

//structure qui regroupe toutes les variables volantes de l'éditeur
struct EditorContext {
    int compteurModifs = 0; //un compteur pour dire que
    bool flag_changements = false;
    float cubePosition[3] = {0.0f, 0.0f, 0.0f};
    
    //la camera
    bool modeFlyActif = false;
    float tempsMaintien = 0.0f;//le temps actuel accumulé
    float tempsExige = 0.5f;//TODO issue #7
    char axe_en_cours = '0';

    CameraMode modeCameraActif = CAMERA_FREE;
    bool perspect = true;
    bool orto = false;
    int type_projection_camera = CAMERA_PERSPECTIVE;
    std::string code_preview;

    //Shaders
    std::string codeFragmentShader = "#version 330\n"
"\nin vec3 fragPosition;\n"
"in vec2 fragTexCoord;\n"
"in vec3 fragNormal;\n"
"in vec4 fragColor;\n"
"in vec4 fragPositionLightSpace;\n"
"\n"
"// --- SPOT ---\n"
"#define MAX_SPOTS 32\n"
"#define MAX_SHADOW_SPOTS 4\n"
"uniform int spotCount;\n"
"uniform vec3  spotPos[MAX_SPOTS];\n"
"uniform vec3  spotDirection[MAX_SPOTS];\n"
"uniform vec3  spotColor[MAX_SPOTS];\n"
"uniform float spotPower[MAX_SPOTS];\n"
"uniform float spotAngle[MAX_SPOTS];\n"
"uniform float spotPorte[MAX_SPOTS];\n"
"uniform int spotShadowIndex[MAX_SPOTS];\n"
"uniform mat4 lightVPSpot[MAX_SHADOW_SPOTS];\n"
"uniform sampler2D shadowMapSpot[MAX_SHADOW_SPOTS];\n"
"\n"
"// --- SOLEIL (Lumière Globale) ---\n"
"uniform vec3 sunDirection;\n"
"uniform vec3 sunColor;\n"
"uniform float sunPower;\n"
"uniform sampler2D shadowMap;\n"
"\n"
"// --- AMPOULES (Lumières Locales) ---\n"
"#define MAX_LIGHTS 32\n"
"uniform int LightCount;\n"
"uniform vec3 lightPos[MAX_LIGHTS];\n"
"uniform vec3 lightColor[MAX_LIGHTS];\n"
"uniform float lightIntensity[MAX_LIGHTS]; // Rayon d'action\n"
"uniform float lightPower[MAX_LIGHTS];     // Puissance\n"
"\n"
"// --- AREA LIGHTS ---\n"
"#define MAX_AREAS 32\n"
"uniform int areaLightCount;\n"
"uniform vec3  areaPos[MAX_AREAS];\n"
"uniform vec3  areaDirection[MAX_AREAS]; // Normale du panneau (vers où il éclaire)\n"
"uniform vec3  areaRight[MAX_AREAS];     // Vecteur axe X normalisé\n"
"uniform vec3  areaUp[MAX_AREAS];        // Vecteur axe Z/Y normalisé (second axe du plan)\n"
"uniform vec2  areaTaille[MAX_AREAS];      // (largeur, hauteur)\n"
"uniform vec3  areaColor[MAX_AREAS];\n"
"uniform float areaPuissance[MAX_AREAS];\n"
"uniform float areaPorte[MAX_AREAS];\n"
"\n"
"// --- VUE ET MATÉRIEL ---\n"
"uniform vec3 viewPos;\n"
"uniform sampler2D texture0;\n"
"uniform vec4 colDiffuse;\n"
"\n"
"out vec4 finalColor;\n"
"//CALCUL OMBRE\n"
"float CalculerOmbre(sampler2D smap, vec4 fragPosLightSpace, vec3 normal, vec3 lightDir, float biasBase) {\n"
"    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;\n"
"    projCoords = projCoords * 0.5 + 0.5;\n"
"    if(projCoords.z > 1.0 || projCoords.x < 0.0 || projCoords.x > 1.0 || projCoords.y < 0.0 || projCoords.y > 1.0) return 0.0;\n"
"    float currentDepth = projCoords.z;\n"
"    float bias = max(biasBase * (1.0 - dot(normal, lightDir)), biasBase * 0.15);\n"
"    float shadow = 0.0;\n"
"    vec2 texelSize = 1.0 / textureSize(smap, 0);\n"
"    for(int x = -1; x <= 1; ++x)\n"
"        for(int y = -1; y <= 1; ++y) {\n"
"            float pcfDepth = texture(smap, projCoords.xy + vec2(x, y) * texelSize).r;\n"
"            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;\n"
"        }\n"
"    return shadow / 9.0;\n"
"}\n"
"//calcul spotlight\n"
"// Fonction utilitaire pour contourner la limite d'indexation des samplers en GLSL 3.30\n"
"float CalculerOmbreSpot(int shadowIdx, vec3 fragPos, vec3 normal, vec3 lightDir) {\n"
"    if (shadowIdx < 0 || shadowIdx >= MAX_SHADOW_SPOTS) return 0.0; // Pas d'ombre = éclairé\n"
"    vec4 fragPosLightSpace = lightVPSpot[shadowIdx] * vec4(fragPos, 1.0);\n"
"    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;\n"
"    projCoords = projCoords * 0.5 + 0.5;\n"
"    if (projCoords.z > 1.0 || projCoords.x < 0.0 || projCoords.x > 1.0 || projCoords.y < 0.0 || projCoords.y > 1.0) {\n"
"        return 0.0;\n"
"    }\n"
"    float closestDepth = 1.0;\n"
"    if (shadowIdx == 0)      closestDepth = texture(shadowMapSpot[0], projCoords.xy).r;\n"
"    else if (shadowIdx == 1) closestDepth = texture(shadowMapSpot[1], projCoords.xy).r;\n"
"    else if (shadowIdx == 2) closestDepth = texture(shadowMapSpot[2], projCoords.xy).r;\n"
"    else if (shadowIdx == 3) closestDepth = texture(shadowMapSpot[3], projCoords.xy).r;\n"
"    float bias = max(0.005 * (1.0 - dot(normal, lightDir)), 0.0005);\n"
"    return (projCoords.z - bias > closestDepth) ? 1.0 : 0.0;\n"
"}\n"
"vec3 IntegrateEdgeVec(vec3 v1, vec3 v2) {\n"
"    float x = dot(v1, v2);\n"
"    float y = abs(x);\n"
"    float a = 0.8543985 + (0.4965155 + 0.0145206 * y) * y;\n"
"    float b = 3.4175940 + (4.1616724 + y) * y;\n"
"    float v = a / b;\n"
"    float thetaSinTheta = (x > 0.0) ? v : 0.5 * inversesqrt(max(1.0 - x * x, 1e-7)) - v;\n"
"    return cross(v1, v2) * thetaSinTheta;\n"
"}\n"
"float AreaDiffuse(vec3 N, vec3 P, vec3 c0, vec3 c1, vec3 c2, vec3 c3) {\n"
"    vec3 v0 = normalize(c0 - P);\n"
"    vec3 v1 = normalize(c1 - P);\n"
"    vec3 v2 = normalize(c2 - P);\n"
"    vec3 v3 = normalize(c3 - P);\n"
"    vec3 f = IntegrateEdgeVec(v0, v1) + IntegrateEdgeVec(v1, v2)\n"
"           + IntegrateEdgeVec(v2, v3) + IntegrateEdgeVec(v3, v0);\n"
"    float l = length(f);\n"
"    // approximation de l'horizon (même formule que three.js)\n"
"    return max((l * l + dot(f, N)) / (l + 1.0), 0.0) / (2.0 * 3.14159265);\n"
"}\n"
"\n"
"void main(){\n"
"    // 1. Couleur de base de l'objet\n"
"    vec4 texelColor = texture(texture0, fragTexCoord);\n"
"    vec3 objetCouleur = texelColor.rgb * colDiffuse.rgb;\n"
"\n"
"    // 2. Lumière Ambiante (pour ne pas avoir de noir absolu)\n"
"    float ambientStrength = 0.1;\n"
"    vec3 resultat = ambientStrength * objetCouleur;\n"
"\n"
"    vec3 norm = normalize(fragNormal);\n"
"    vec3 viewDir = normalize(viewPos - fragPosition);\n"
"\n"
"// AREA LIGHTS\n"
"    for (int i = 0; i < areaLightCount && i < MAX_AREAS; i++) {\n"
"        if (areaPuissance[i] > 0.0) {\n"
"            vec3 dirPanel  = normalize(areaDirection[i]);\n"
"            if (dot(fragPosition - areaPos[i], dirPanel) > 0.0){\n"
"            vec3 rightAxis = normalize(areaRight[i]);\n"
"            vec3 upAxis    = normalize(areaUp[i]);\n"
"            float halfW = areaTaille[i].x * 0.5;\n"
"            float halfH = areaTaille[i].y * 0.5;\n"
"            vec3 hr = rightAxis * halfW;\n"
"            vec3 hu = upAxis * halfH;\n"
"            vec3 c0 = areaPos[i] - hr - hu;\n"
"            vec3 c1 = areaPos[i] + hr - hu;\n"
"            vec3 c2 = areaPos[i] + hr + hu;\n"
"            vec3 c3 = areaPos[i] - hr + hu;\n"
"            float form = AreaDiffuse(norm, fragPosition, c0, c3, c2, c1);\n"
"            // fenêtre douce de portée, sans coupure dure\n"
"            float dCentre = length(areaPos[i] - fragPosition);\n"
"            float att = clamp(1.0 - dCentre / areaPorte[i], 0.0, 1.0);\n"
"            resultat += form * areaColor[i] * objetCouleur * areaPuissance[i] * att;\n"
"            }\n"
"        }\n"
"    }\n"
"    //SOLEIL\n"
"    vec3 sunDir = normalize(-sunDirection);\n"
"    float diffSun = max(dot(norm, sunDir), 0.0);\n"
"    vec3 diffuseSun = diffSun * sunColor * objetCouleur;\n"
"    \n"
"    vec3 reflectDirSun = reflect(-sunDir, norm);\n"
"    float specSun = pow(max(dot(viewDir, reflectDirSun), 0.0), 32.0);\n"
"    vec3 specularSun = 0.5 * specSun * sunColor;\n"
"    \n"
"    // CALCUL DE L'OMBRE (0.0 = pas d'ombre, 1.0 = totalement dans l'ombre)\n"
"    float shadow = CalculerOmbre(shadowMap, fragPositionLightSpace, norm, sunDir, 0.002);\n"
"    \n"
"    // On applique l'ombre uniquement sur l'impact du soleil\n"
"    resultat += (diffuseSun + specularSun) * sunPower * (1.0 - shadow);\n"
"\n"
"    for (int i = 0; i < spotCount && i < MAX_SPOTS; i++) {\n"
"        if (spotPower[i] > 0.0) {\n"
"            vec3 toLight = spotPos[i] - fragPosition;\n"
"            float dist = length(toLight);\n"
"            vec3 L = toLight / dist;\n"

"            float cosAngle = dot(-L, normalize(spotDirection[i]));\n"
"            float cosOuter = cos(radians(spotAngle[i] * 0.5));\n"
"            float cosInner = cos(radians(spotAngle[i] * 0.5 * 0.8));\n"

"            float cone = smoothstep(cosOuter, cosInner, cosAngle);\n"
"            float att = clamp(1.0 - dist / spotPorte[i], 0.0, 1.0);\n"
"            att *= att;\n"
"            float diffS = max(dot(norm, L), 0.0);\n"
"            vec3 refl = reflect(-L, norm);\n"
"            float specS = pow(max(dot(viewDir, refl), 0.0), 32.0);\n"
"             vec3 spotRes = diffS * spotColor[i] * objetCouleur + 0.5 * specS * spotColor[i];\n"
"             float ombre = CalculerOmbreSpot(spotShadowIndex[i], fragPosition + norm * 0.03, norm, L);\n" //norm * 0.03 pour decalage anti acné
"             resultat += spotRes * spotPower[i] * cone * att * (1.0 - ombre);\n"
"        }\n"
"    }\n"
"    //AMPOULES LOCALES\n"
"    for(int i = 0; i < LightCount && i < MAX_LIGHTS; i++){\n"
"         float distance = length(lightPos[i] - fragPosition);\n"
"         float attenuation = clamp(1.0 - (distance / lightIntensity[i]), 0.0, 1.0);\n"
"         attenuation *= attenuation;\n"
"         vec3 lightDir = normalize(lightPos[i] - fragPosition);\n"
"         float diff = max(dot(norm, lightDir), 0.0);\n"
"         vec3 diffuse = diff * lightColor[i] * objetCouleur;\n"
"         vec3 reflectDir = reflect(-lightDir, norm);  \n"
"         float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);\n"
"         vec3 specular = 0.5 * spec * lightColor[i];\n"
"         resultat += (diffuse + specular) * attenuation * lightPower[i]; \n"
"    }\n"
"\n"
"    finalColor = vec4(resultat, texelColor.a * colDiffuse.a);\n"
"}\n";

// Dans EditorContext
std::string codeVertexShader = "#version 330\n"
"in vec3 vertexPosition;\n"
"in vec2 vertexTexCoord;\n"
"in vec3 vertexNormal;\n"
"in vec4 vertexColor;\n"
"uniform mat4 mvp;\n"
"uniform mat4 matModel;\n"
"uniform mat4 lightVP;\n"
"out vec3 fragPosition;\n"
"out vec2 fragTexCoord;\n"
"out vec3 fragNormal;\n"
"out vec4 fragColor;\n"
"out vec4 fragPositionLightSpace;\n"
"void main(){\n"
"    vec4 worldPos = matModel * vec4(vertexPosition, 1.0);\n"
"    fragPosition = vec3(matModel * vec4(vertexPosition, 1.0));\n"
"    fragTexCoord = vertexTexCoord;\n"
"    fragColor = vertexColor;\n"
"    fragNormal = normalize(vec3(matModel * vec4(vertexNormal, 0.0)));\n"
"    fragPositionLightSpace = lightVP * (worldPos + vec4(fragNormal * 0.03, 0.0));\n"
"    gl_Position = mvp * vec4(vertexPosition, 1.0);\n"
"}\n";

    std::string nom_nouveau_shader = "ShaderLive";

    //les materiaux
    ManagerMateriel* banque_materiaux = nullptr;
    ShaderManager* gestionnaire_shaders = nullptr;
    ManagerModele* gestionnaire_modeles = nullptr;
    std::string nom_nouveau_materiau = "Nouveau_Materiau" + std::string(64, '\0');

    std::vector <std::string> liste_log;//les logs
    bool defiler_log = false;

    //liste des uniform possibles
    using UniformValue = std::variant<int, float, Vector2, Vector3, Vector4, Matrix>;
    //dictionaire globale des uniforms :
    std::unordered_map<std::string, UniformValue> variables_globales;

    ImGuizmo::OPERATION gizmo_operation;
    ImGuizmo::MODE gizmo_mode;

    bool activerOmbres = true;
    int shadowMapResolution = 1024;//TODO rendre ça changeable
    RenderTexture2D shadowMapTarget;

};

struct Parametres {
    int limiteSauvgarde = 50;
    int Plein_ecran = 0;
    int screenWidth = 1280; //c'est la taille de la fenetre
    int screenHeight = 720; //c'est la taille de la fenetre
    float Chronos_sauvegarde = 0.0f; //on attend ce temps avant d'ecrire sur le json (pour épargner le disque dur)
    bool attente_sauvegarde; //flag
    int nb_lignes_max_console = 500;

    int res_preview_x = 640;//TODO securite pour garder le ratio 16:9
    int res_preview_y = 360;
};

