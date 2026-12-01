#pragma once
#include "GameCamera/GameCamera.h"
#include "Input/Input.h"

//個人設定
class Option {
private:
	//設定内容
	struct OptionState {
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

	//適応されている設定
	OptionState state_;
	//変更中の設定
	OptionState changingState_;

	//カテゴリー
	enum class OptionCategory {
		Camera,
	};
	//選択中のカテゴリー
	OptionCategory selectedOptionCategory_;

	//設定項目
	enum class OptionItem {
		lockOnCameraBaseOffsetY,
		lockOnCameraBaseOffsetZ,
		LockOnCameraSideOffset,
		IsChangeCameraButtonHold,
		MainCameraType,
	};
	//選択中の項目
	OptionItem selectedOptionItem_;

	std::weak_ptr<Input> input_;
	int16_t keyHoldTime_;

public:
	//初期化
	void Initialize(std::weak_ptr<Input> input);
	//更新処理
	void Update();
	//描画処理
	void Draw();

	//書き込み
	void Save(std::string filePath);
	//読み込み
	void Load(std::string filePath);
	//デフォルト設定
	void Default();
	//カーソル移動
	void MoveCursor();

private:
	//左右移動で移動する設定項目
	template <typename T>
	void OptionItemSlider(T& optionItem, T value, Pad pad, Keyboard keyboard) const;
	//ボタンで移動する設定項目
	void OptionItemButton(int& optionItem, Pad pad, Keyboard keyboard) const;
	//カメラを選択する設定項目
	void CameraTypeSlider(GameCamera::CameraType optionItem, Pad pad, Keyboard keyboard) const;
};