#pragma once
#include "SceneNode.h"


class LumiereOmbreNode : public SceneNode {
    public :
    std::string nom_uniform_vp = "lightVP";
    std::string nom_uniform_shadow = "shadowMap";
    Vector3 couleur_lumiere;
    float puissance = 1.0f;
    bool est_allume = true;
    bool Ombre = true;
    int res_shadowmap = 1024;
    int index_ombre = 0;
    float near_ombre = 1.0f;
    float far_ombre  = 60.0f;
    Camera3D ombre_cam = {};
    RenderTexture2D texture_ombre = {};
    Matrix lightViewProj = {};
        LumiereOmbreNode();
        
        //securite
        LumiereOmbreNode(const LumiereOmbreNode&) = delete;
        LumiereOmbreNode& operator=(const LumiereOmbreNode&) = delete;

        virtual ~LumiereOmbreNode();
        
        virtual void changement_shadowmap();
        //virtual void Maj_camera_Ombre() = 0; jsp si ça sert ou pas de deleguer dans une fonction autre que update
        void BindShadowEditeur(EditorContext& variables, int& slotTexture);
        void GenererOmbreEditeur(EditorContext&, std::vector<std::unique_ptr<SceneNode>>& noeuds);
        std::string GetShadowPassCode(EditorContext& Les_variables, std::string Liste_rendu_ombre) override;
        std::string GetShadowBindCode(EditorContext&) override;
        std::string GetShadowUnbindCode() override;
        std::string GetCleanupCode()override;
};
