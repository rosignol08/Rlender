#pragma once
#include "LumiereOmbreNode.h"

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
        std::string GetInitCode(EditorContext& variables) override;
        std::string GetUpdateCode(EditorContext& variables) override;
        std::string GetDrawCode() override;
        std::string GetCleanupCode() override;
        std::unique_ptr<SceneNode> Cloner() override;
        std::string GetType() const override {
            return "AreaLightNode";
        }
        BoundingBox GetBoiteCollision() override;
};