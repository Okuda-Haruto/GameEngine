#include "Option.h"
#include "JsonUtils.h"
#include "Easing.h"
#include "Operation/Operation.h"

constexpr float kFPS = 1.0f / 60.0f;

void Option::Initialize(std::string filePath) {
	Load(filePath);
}

void Option::Save(std::string filePath) {
	nlohmann::json optionJson;

	//ファイル書き出し部分
	std::ofstream file(filePath);
	file << optionJson.dump(4);
	file.close();
}

void Option::Load(std::string filePath) {
	//読み込むJsonファイル
	std::ifstream file(filePath.c_str());
	if (!file.is_open()) {
		Default();
		return;
	}

	nlohmann::json optionJson;
	file >> optionJson;
	file.close();
}

void Option::Default() {
	contents_ = {};
	contents_.lockOnCameraBaseOffsetZ = 10.0f;
	contents_.lockOnCameraBaseOffsetY = 2.5f;
	contents_.lockOnCameraSideOffset = 2.0f;
	contents_.isChangeCameraButtonHold = true;
	contents_.mainCameraType = GameCamera::CameraType::WideViewCamera;
}