#pragma once
#include "raylib.h"
#include "raymath.h"
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <cmath>
//section de code de la part de gemini revue par moi
class SceneNode;

enum class ModeInterpolation {
    Constant = 0, //instant (pour allumer/éteindre / téléporter)
    Lineaire = 1, //vitesse constante
    Smooth   = 2  //accélération et décélération douces (Smoothstep)
};

enum class ProprieteAnimable {
    Position, //vector3
    Rotation, //quaternion (orientation)
    Taille, //vector3 (scale)
    Puissance, //float (lum)
    Couleur //vector3 (lum)
};

struct KeyframeVec3 {
    float temps = 0.0f;
    Vector3 valeur = { 0.0f, 0.0f, 0.0f };
    ModeInterpolation interp = ModeInterpolation::Smooth;
};

struct KeyframeQuat {
    float temps = 0.0f;
    Quaternion valeur = QuaternionIdentity();
    ModeInterpolation interp = ModeInterpolation::Smooth;
};

struct KeyframeFloat {
    float temps = 0.0f;
    float valeur = 0.0f;
    ModeInterpolation interp = ModeInterpolation::Smooth;
};

struct AnimationTrack {
    std::string nom_cible;
    ProprieteAnimable propriete;

    std::vector<KeyframeVec3> clesVec3;
    std::vector<KeyframeQuat> clesQuat;
    std::vector<KeyframeFloat> clesFloat;

    void AjouterCleVec3(float temps, Vector3 val, ModeInterpolation interp = ModeInterpolation::Smooth);
    void AjouterCleQuat(float temps, Quaternion val, ModeInterpolation interp = ModeInterpolation::Smooth);
    void AjouterCleFloat(float temps, float val, ModeInterpolation interp = ModeInterpolation::Smooth);
    void SupprimerCle(float temps, float tolerance = 0.02f);
};

struct AnimationClip {
    std::string nom = "Animation_0";
    float duree = 5.0f;
    float temps_actuel = 0.0f;
    bool en_lecture = false;
    bool boucle = true;

    std::vector<AnimationTrack> pistes;

    //chope ou cree la piste correspondant à un objet et une propriété
    AnimationTrack& ObtenirOuCreerPiste(const std::string& nom_noeud, ProprieteAnimable prop);

    //lis toutes les pistes à `temps_actuel` et maj des nœuds de la scène
    void Appliquer(std::vector<std::unique_ptr<SceneNode>>& sceneNodes) const;
};