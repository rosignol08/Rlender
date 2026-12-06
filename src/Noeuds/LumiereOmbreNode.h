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

class SoleilNode : public LumiereOmbreNode {
    public:
        Vector3 direction;

        SoleilNode();
        void Update(EditorContext& variables) override;
        void Draw(EditorContext& variables) override;
        std::unique_ptr<SceneNode> Cloner() override;
        std::string GetUpdateCode(EditorContext& variables) override;
        std::string GetDrawCode() override;
        std::string GetInitCode(EditorContext& variables) override;
        std::string GetType() const override {
            return "SoleilNode";
        }
        BoundingBox GetBoiteCollision() override;
};

class SpotNode : public LumiereOmbreNode {
    public:
        int index_spot = 0;
        float porte = 1.0f;
        float angle = 45.0f;//angle cone
        float angle_interieur = 30.0f; //adoucissement bords
        Vector3 direction;
    
        //nom_uniform_vp = "lightVPSpot";
        //nom_uniform_shadow = "shadowMapSpot";
        SpotNode();
        
        void Update(EditorContext& variables) override;
        void Draw(EditorContext& variables) override;
        std::unique_ptr<SceneNode> Cloner() override;
        std::string GetUpdateCode(EditorContext& variables) override;
        std::string GetDrawCode() override;
        std::string GetInitCode(EditorContext& variables) override;
        std::string GetType() const override {
            return "SpotNode";
        }
        BoundingBox GetBoiteCollision() override;
};

class AreaLightNode : public LumiereOmbreNode{
    public:
    Vector3 direction;
    Vector3 right;
    Vector3 up;
    int index_area;
    float porte;
    Model surface;
    void changement_shadowmap() override;//redéclaration pour dire qu'on fait rien au cas où
    AreaLightNode();
    ~AreaLightNode();
        void Update(EditorContext& variables) override;
        void Draw(EditorContext& variables) override;
        std::unique_ptr<SceneNode> Cloner() override;
        std::string GetUpdateCode(EditorContext& variables) override;
        std::string GetDrawCode() override;
        std::string GetInitCode(EditorContext& variables) override;
        std::string GetType() const override {
            return "AreaLightNode";
        }
        BoundingBox GetBoiteCollision() override;
};

//fonction utilitaire pour les lumieres
//Copyright (c) 2023-2025 TheManTheMythTheGameDev (@TheManTheMythTheGameDev)
RenderTexture2D LoadShadowmapRenderTexture(int width, int height);

// Unload shadowmap render texture from GPU memory (VRAM)
void UnloadShadowmapRenderTexture(RenderTexture2D target);
