#include "Object.h"
#include "GameEngine.h"
#include "LoadObjFile.h"

constexpr float kFPS = 1.0f / 60.0f;

std::shared_ptr<Camera> Object::defaultCamera_;

Object::~Object() {

}

void Object::Initialize(std::weak_ptr<Model> model) {

	model_ = model;

	//パーツの数をオフセットの数に合わせる
	parts_.resize(model_.lock()->GetOffsets().size());

	for (int i = 0; i < parts_.size(); i++) {
		//初期値としてモデルのテスクチャを得る
		parts_[i].textureIndex = model_.lock()->GetTextureIndex(i);

		parts_[i].material = std::make_shared<Material>();
		parts_[i].material->color = { 1.0f,1.0f,1.0f,1.0f };
		parts_[i].material->reflection = REFLECTION_HalfLambert;
		parts_[i].material->shininess = 40.0f;
		parts_[i].material->environmentCoefficient = 0.0f;

		parts_[i].transform = std::make_shared<SRT>();
		*parts_[i].transform = {};
		parts_[i].transform->scale = { 1.0f,1.0f,1.0f };

		parts_[i].UVtransform = {};
		parts_[i].UVtransform.scale = { 1.0f,1.0f,1.0f };

		parts_[i].material->shading = SHADING_Blinn_Phong;
	}

	transform_ = {};
	transform_.scale = { 1.0f,1.0f,1.0f };

	if (defaultCamera_ != nullptr) {
		camera_ = defaultCamera_;
	}

	isUseAnimation_ = false;
	animationName_ = {};
	isLoopAnimation_ = false;
	animationTime_ = 0.0f;

	bones_ = model_.lock()->GetBones();

	skeleton_ = model_.lock()->GetSkeleton();

	//アニメーションがあるなら得る
	if (model_.lock()->GetAnimationDatas().size() > 0) {
		animationName_ = model_.lock()->GetAnimationDatas().begin()->first;
	}
}

void Object::Update() {
	//アニメーションするなら
	if (isUseAnimation_) {
		animationTime_ += kFPS;
		if (isLoopAnimation_) {
			AnimationData animationData = model_.lock()->GetAnimationData(animationName_);
			animationTime_ = std::fmod(animationTime_,animationData.duration);
		}
		model_.lock()->BoneAnimation(skeleton_, animationTime_, animationName_, interpolation_);

	}

	for (Joint& joint : skeleton_.joints) {
		joint.transform = {
			{ 1,1,1 },
			IdentityQuaternion(),
			{ 0,0,0 },
		};
		joint.localMatrix = MakeQuaternionMatrix(joint.transform.scale, joint.transform.rotate, joint.transform.translate);
		if (joint.parent) {	//親がいれば親の行列を掛ける
			joint.skeletonSpaceMatrix = joint.localMatrix * skeleton_.joints[*joint.parent].skeletonSpaceMatrix;
		} else {
			joint.skeletonSpaceMatrix = joint.localMatrix;
		}
	}

	for (int i = 0; i < bones_.size(); i++) {
		if (i > 128)break;
		*bones_[i].finalMatrix = bones_[i].offsetMatrix * skeleton_.joints[skeleton_.jointMap[bones_[i].name]].skeletonSpaceMatrix;
	}
}

void Object::Draw3D() {
	GameEngine::DrawObject_3D(this, directionalLight_.lock(), pointLight_.lock(), spotLight_.lock(),0, animationTime_);
}

void Object::Draw3D(uint32_t index) {
	GameEngine::DrawParts_3D(this, index, directionalLight_.lock(), pointLight_.lock(), spotLight_.lock());
}

void Object::Draw2D() {
	GameEngine::DrawObject_2D(this, directionalLight_.lock());
}

void Object::Draw2D(uint32_t index) {
	GameEngine::DrawParts_2D(this, index, directionalLight_.lock());
}

void Object::SetReflection(UINT reflection) {
	for (int i = 0; i < parts_.size(); i++) {
		parts_[i].material->reflection = reflection;
	}
}

void Object::SetShading(UINT shading) {
	for (int i = 0; i < parts_.size(); i++) {
		parts_[i].material->shading = shading;
	}
}

void Object::SetShininess(float shininess) {
	for (int i = 0; i < parts_.size(); i++) {
		parts_[i].material->shininess = shininess;
	}
}

const Bone& Object::GetBone(std::string name) {
	for (const auto& bone : bones_) {
		if (bone.name == name) {
			return bone;
		}
	}

	assert(0);

	return bones_[0];
}