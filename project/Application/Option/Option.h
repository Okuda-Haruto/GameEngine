#pragma once
#include "GameCamera/GameCamera.h"
#include "Sprite/Sprite.h"
#include "Input/Input.h"

//設定内容
struct OptionContents {
	//注目視点カメラオフセットY
	float lockOnCameraBaseOffsetY;
	//注目視点カメラオフセットZ
	float lockOnCameraBaseOffsetZ;
	//注目視点肩越しずらし
	float lockOnCameraSideOffset;
	//カメラ切り替えを長押ししている間だけにする
	int isChangeCameraButtonHold;
	//メインとなるカメラ
	GameCamera::CameraType mainCameraType;
};

//個人設定
class Option {
private:

	//適応されている設定
	OptionContents contents_;

	Option() = default;
	~Option() = default;
	Option(Option&) = delete;
	Option& operator=(Option&) = delete;

public:

	//シングルトンインスタンスの取得
	static Option* GetInstance()
	{
		static Option instance;
		return &instance;
	}

	//初期化
	void Initialize(std::string filePath);

	//書き込み
	void Save(std::string filePath);
	//読み込み
	void Load(std::string filePath);
	//デフォルト設定
	void Default();

	void SetOptionContents(OptionContents contents) { contents_ = contents; }
	OptionContents GetOptionContents() { return contents_; }
};