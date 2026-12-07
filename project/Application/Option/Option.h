#pragma once
#include "GameCamera/GameCamera.h"
#include "Sprite/Sprite.h"
#include "Input/Input.h"

//個人設定
class Option {
private:
	//遷移
	enum class OptionState {
		Opening, 
		Open,
		Closing
	};
	OptionState state_;

	//スプライト
	std::vector<std::unique_ptr<Sprite>> optionItemSprites_;
	std::vector<Vector2> optionItemSpritePositions_;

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

	//適応されている設定
	OptionContents contents_;
	//変更中の設定
	OptionContents changingContents_;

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

	//最大メニューイーズイン時間
	const float kMaxMenuEaseTime = 0.25f;
	//メニューイーズイン時間
	float menuEaseTime_;

	//終了済みか
	bool isEnd_;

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

	void Open();

	bool IsEnd() const { return isEnd_; }

private:
	//左右移動で移動する設定項目
	template <typename T>
	void OptionItemSlider(T& optionItem, T value, Pad pad, Keyboard keyboard) const;
	//ボタンで移動する設定項目
	void OptionItemButton(int& optionItem, Pad pad, Keyboard keyboard) const;
	//カメラを選択する設定項目
	void CameraTypeSlider(GameCamera::CameraType optionItem, Pad pad, Keyboard keyboard) const;
};