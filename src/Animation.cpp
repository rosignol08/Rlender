#include "Animation.h"
#include "Noeuds/SceneNode.h"
#include "Noeuds/SpotNode.h"
#include "Noeuds/SoleilNode.h"
#include "Noeuds/AreaLightNode.h"
#include "Noeuds/LumiereOmbreNode.h"
#include "Noeuds/LightNode.h"

//definition du code d'animation de gemini
// --- Helper générique d'évaluation temporelle ---
template <typename TKf, typename TVal, typename TLerp>
static TVal EvaluerCles(const std::vector<TKf>& cles, float t, TVal defaut, TLerp fnLerp) {
    if (cles.empty()) return defaut;
    if (cles.size() == 1 || t <= cles.front().temps) return cles.front().valeur;
    if (t >= cles.back().temps) return cles.back().valeur;

    for (size_t i = 0; i < cles.size() - 1; ++i) {
        const TKf& a = cles[i];
        const TKf& b = cles[i + 1];
        if (t >= a.temps && t <= b.temps) {
            float dt = b.temps - a.temps;
            if (dt <= 0.0001f || a.interp == ModeInterpolation::Constant) {
                return a.valeur;
            }
            float u = (t - a.temps) / dt;
            if (a.interp == ModeInterpolation::Smooth) {
                u = u * u * (3.0f - 2.0f * u);
            }
            return fnLerp(a.valeur, b.valeur, u);
        }
    }
    return cles.back().valeur;
}

//ajout/ecrasement de clés (tri automatique par temps)
template <typename TKf, typename TVal>
static void InsererOuMajCle(std::vector<TKf>& cles, float temps, TVal val, ModeInterpolation interp) {
    for (auto& c : cles) {
        if (std::fabs(c.temps - temps) < 0.015f) {
            c.valeur = val;
            c.interp = interp;
            return;
        }
    }
    cles.push_back({ temps, val, interp });
    std::sort(cles.begin(), cles.end(), [](const TKf& a, const TKf& b) {
        return a.temps < b.temps;
    });
}

void AnimationTrack::AjouterCleVec3(float temps, Vector3 val, ModeInterpolation interp) {
    InsererOuMajCle(clesVec3, temps, val, interp);
}

void AnimationTrack::AjouterCleQuat(float temps, Quaternion val, ModeInterpolation interp) {
    InsererOuMajCle(clesQuat, temps, val, interp);
}

void AnimationTrack::AjouterCleFloat(float temps, float val, ModeInterpolation interp) {
    InsererOuMajCle(clesFloat, temps, val, interp);
}

void AnimationTrack::SupprimerCle(float temps, float tolerance) {
    auto pred = [temps, tolerance](const auto& c) { return std::fabs(c.temps - temps) <= tolerance; };
    clesVec3.erase(std::remove_if(clesVec3.begin(), clesVec3.end(), pred), clesVec3.end());
    clesQuat.erase(std::remove_if(clesQuat.begin(), clesQuat.end(), pred), clesQuat.end());
    clesFloat.erase(std::remove_if(clesFloat.begin(), clesFloat.end(), pred), clesFloat.end());
}

AnimationTrack& AnimationClip::ObtenirOuCreerPiste(const std::string& nom_noeud, ProprieteAnimable prop) {
    for (auto& p : pistes) {
        if (p.nom_cible == nom_noeud && p.propriete == prop) {
            return p;
        }
    }
    AnimationTrack nouvelle;
    nouvelle.nom_cible = nom_noeud;
    nouvelle.propriete = prop;
    pistes.push_back(std::move(nouvelle));
    return pistes.back();
}

void AnimationClip::Appliquer(std::vector<std::unique_ptr<SceneNode>>& sceneNodes) const {
    for (const auto& piste : pistes) {
        // Recherche du nœud cible dans la scène
        SceneNode* cible = nullptr;
        for (const auto& n : sceneNodes) {
            if (n->nom == piste.nom_cible) {
                cible = n.get();
                break;
            }
        }
        if (!cible) continue;

        switch (piste.propriete) {
            case ProprieteAnimable::Position:
                cible->position = EvaluerCles(piste.clesVec3, temps_actuel, cible->position, Vector3Lerp);
                break;

            case ProprieteAnimable::Rotation: {
                Quaternion q = EvaluerCles(piste.clesQuat, temps_actuel, cible->orientation,
                    [](Quaternion a, Quaternion b, float u) {
                        return QuaternionNormalize(QuaternionSlerp(a, b, u));
                    });
                cible->orientation = q;
                Vector3 euler = QuaternionToEuler(q);
                cible->rotation = { euler.x * RAD2DEG, euler.y * RAD2DEG, euler.z * RAD2DEG };
                break;
            }

            case ProprieteAnimable::Taille:
                cible->taille = EvaluerCles(piste.clesVec3, temps_actuel, cible->taille, Vector3Lerp);
                break;

            case ProprieteAnimable::Puissance: {
                float val = EvaluerCles(piste.clesFloat, temps_actuel, 1.0f, Lerp);
                if (auto* lumOmbre = dynamic_cast<LumiereOmbreNode*>(cible)) lumOmbre->puissance = val;
                else if (auto* lumPoint = dynamic_cast<LightNode*>(cible))   lumPoint->puissance = val;
                break;
            }

            case ProprieteAnimable::Couleur: {
                Vector3 col = EvaluerCles(piste.clesVec3, temps_actuel, Vector3{1, 1, 1}, Vector3Lerp);
                if (auto* lumOmbre = dynamic_cast<LumiereOmbreNode*>(cible)) lumOmbre->couleur_lumiere = col;
                else if (auto* lumPoint = dynamic_cast<LightNode*>(cible))   lumPoint->couleur_lumiere = col;
                break;
            }
        }
    }
}
