#pragma once
#include "LumiereOmbreNode.h"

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
        std::string GetCleanupCode() override;
        std::string GetType() const override {
            return "SoleilNode";
        }
        BoundingBox GetBoiteCollision() override;
};