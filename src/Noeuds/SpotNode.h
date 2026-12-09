#pragma once
#include "LumiereOmbreNode.h"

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
        std::string GetInitCode(EditorContext& variables) override;
        std::string GetUpdateCode(EditorContext& variables) override;
        std::string GetDrawCode() override;
        //std::string GetCleanupCode() override;
        std::string GetType() const override {
            return "SpotNode";
        }
        BoundingBox GetBoiteCollision() override;
};