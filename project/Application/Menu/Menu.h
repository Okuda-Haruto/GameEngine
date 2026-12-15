#pragma once
#include "GameCamera/GameCamera.h"
#include "Sprite/Sprite.h"
#include "InstancingSprite/InstancingSprite.h"
#include "Input/Input.h"
#include "Option/Option.h"

#include <stack>

class Stage;

//個人設定
class Menu {
private:
	//遷移
	enum class MenuState {
		Opening,
		Open,
		Closing
	};
	MenuState state_;

	//カテゴリー
	enum class MenuCategory {
		//メインメニュー
		Main,
		//オプション画面
		Option_Main,
		//カメラオプション
		Option_Camera,
	};
	//選択中のカテゴリー
	MenuCategory selectedMenuCategory_;


	//スプライト
	std::unordered_map<MenuCategory, std::vector<std::unique_ptr<Sprite>>> menuItemSprites_;
	std::unordered_map<MenuCategory, std::vector<Vector2>> menuItemSpritePositions_;

	std::unique_ptr<InstancingSprite> OptionCameraTypeSprite_;
	int OptionCameraTypeSpriteIndex_;
	std::unique_ptr<InstancingSprite> OptionCheckSprite_;
	int OptionCheckSpriteIndex_;
	std::unique_ptr<InstancingSprite> OptionNumberSprite_;
	int OptionNumberSpriteIndex_;

	std::unique_ptr<Sprite> backGroundFadeSprite_;

	int32_t selectSprite_;

	//設定内容
	struct MenuContents {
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

	//設定項目
	enum class MenuItem {
		//ゲームに戻る
		Resume = 0,
		//オプション
		Options,
		//タイトルに戻る
		Title,
		//ゲーム終了
		Exit,

		//カメラ設定
		Option_Camera = 100,

		//注目視点カメラオフセットY
		LockOnCameraBaseOffsetY = 200,
		//注目視点カメラオフセットZ
		LockOnCameraBaseOffsetZ,
		//注目視点肩越しずらし
		LockOnCameraSideOffset,
		//カメラ切り替えを長押ししている間だけにする
		IsChangeCameraButtonHold,
		//メインとなるカメラ
		MainCameraType,

	};
	//選択中の項目
	MenuItem selectedMenuItem_;

	//メニューのスタック
	struct MenuStack {
		MenuCategory category;
		MenuItem item;
	};
	std::stack<MenuStack> menuStack_;

	//適応していない設定
	OptionContents contents_;

	//最大メニューイーズイン時間
	const float kMaxMenuEaseTime = 0.25f;
	//メニューイーズイン時間
	float menuEaseTime_;

	//終了済みか
	bool isEnd_;

	std::weak_ptr<Input> input_;

	const int16_t kMaxKeyHodlTime = 30;
	//キー入力時間
	int16_t keyHoldTime_;
	bool isStickMagunitude_;

	const int16_t kMaxKeyHoldCoolTime = 6;

	int16_t keyHoldCoolTime_;

	Stage* stage_;

public:
	//初期化
	void Initialize(std::weak_ptr<Input> input, Stage* stage);
	//更新処理
	void Update();
	//描画処理
	void Draw();

	void ExitCategory();

	void Open();
	void Close();

	bool IsEnd() const { return isEnd_; }

private:
	//左右移動で移動する設定項目
	template <typename T>
	void MenuItemSlider(T& menuItem, T value, Pad pad, Keyboard keyboard);
	//ボタンで移動する設定項目
	void MenuItemButton(int& menuItem, Pad pad, Keyboard keyboard) const;
	//カメラを選択する設定項目
	void CameraTypeSlider(GameCamera::CameraType& menuItem, Pad pad, Keyboard keyboard);

	void DrawOptionNumber(float optionItem, Vector2 position);
	void DrawOptionCheck(int optionItem, Vector2 position);
	void DrawOptionCameraType(GameCamera::CameraType optionItem, Vector2 position);
};