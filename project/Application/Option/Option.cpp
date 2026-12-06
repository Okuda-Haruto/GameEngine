#include "Option.h"
#include "JsonUtils.h"
#include "Easing.h"
#include "Operation/Operation.h"

constexpr float kFPS = 1.0f / 60.0f;

void Option::Initialize(std::weak_ptr<Input> input) {
	input_ = input;

	state_ = OptionState::Closing;
	isEnd_ = true;

	selectedOptionCategory_ = OptionCategory::Camera;
	selectedOptionItem_ = OptionItem::lockOnCameraBaseOffsetY;

	std::unique_ptr<Sprite> sprite = std::make_unique<Sprite>();
	sprite->Initialize("resources/Option/Option_Camera_Item.png");
	sprite->SetTextureSize(Vector2{ 804.0f , 80.0f });
	sprite->SetSize(Vector2{ 804.0f , 80.0f });
	Vector2 position;
	position = {200,200};
	sprite->SetPosition(position);
	optionItemSpritePositions_.push_back(position);
	optionItemSprites_.push_back(move(sprite));

	keyHoldTime_ = 0;
	menuEaseTime_ = 0;
}

void Option::Update() {
	Pad pad = input_.lock()->GetPad();
	Keyboard keyboard = input_.lock()->GetKeyboard();

	switch (state_)
	{
	case Option::OptionState::Opening:
		if (menuEaseTime_ < kMaxMenuEaseTime) {
			menuEaseTime_ += kFPS;
			if (menuEaseTime_ >= kMaxMenuEaseTime) {
				menuEaseTime_ = kMaxMenuEaseTime;
				state_ = OptionState::Open;
			}
		}

		//更新処理
		for (int i = 0; i < optionItemSprites_.size(); ++i) {
			optionItemSprites_[i]->SetPosition(optionItemSpritePositions_[i] + Easing::EaseOut(Vector2{ 0.0f,1280 }, {}, menuEaseTime_ / kMaxMenuEaseTime));
		}
		break;
	case Option::OptionState::Open:

		//キー入力継続時間
		if (pad.Button[PAD_BUTTON_UP].hold || pad.Button[PAD_BUTTON_DOWN].hold || pad.Button[PAD_BUTTON_RIGHT].hold || pad.Button[PAD_BUTTON_LEFT].hold ||
			keyboard.keys[DIK_UP].hold || keyboard.keys[DIK_DOWN].hold || keyboard.keys[DIK_RIGHT].hold || keyboard.keys[DIK_LEFT].hold ||
			keyboard.keys[DIK_W].hold || keyboard.keys[DIK_S].hold || keyboard.keys[DIK_D].hold || keyboard.keys[DIK_A].hold
			) {
			++keyHoldTime_;
		} else {
			keyHoldTime_ = 0;
		}

		//カテゴリー別でカーソル移動
		switch (selectedOptionCategory_)
		{
		case Option::OptionCategory::Camera:	//カメラカテゴリー
			if (pad.Button[PAD_BUTTON_UP].trigger || (pad.Button[PAD_BUTTON_UP].hold && keyHoldTime_ > 60) ||
				keyboard.keys[DIK_UP].trigger || (keyboard.keys[DIK_UP].hold && keyHoldTime_ > 60) ||
				keyboard.keys[DIK_W].trigger || (keyboard.keys[DIK_W].hold && keyHoldTime_ > 60)) {

				int itemIndex = int(selectedOptionItem_) + 1;
				if (itemIndex > int(OptionItem::MainCameraType)) {
					itemIndex = 0;
				}
				selectedOptionItem_ = OptionItem(itemIndex);
			}
			if (pad.Button[PAD_BUTTON_DOWN].trigger || (pad.Button[PAD_BUTTON_DOWN].hold && keyHoldTime_ > 60) ||
				keyboard.keys[DIK_DOWN].trigger || (keyboard.keys[DIK_DOWN].hold && keyHoldTime_ > 60) ||
				keyboard.keys[DIK_S].trigger || (keyboard.keys[DIK_S].hold && keyHoldTime_ > 60)) {

				int itemIndex = int(selectedOptionItem_) - 1;
				if (itemIndex < 0) {
					itemIndex = int(OptionItem::MainCameraType);
				}
				selectedOptionItem_ = OptionItem(itemIndex);
			}
			break;
		default:
			break;
		}

		//項目別値入力
		switch (selectedOptionItem_)
		{
		case Option::OptionItem::lockOnCameraBaseOffsetY:
			OptionItemSlider(changingContents_.lockOnCameraBaseOffsetY, 0.1f, pad, keyboard);
			break;
		case Option::OptionItem::lockOnCameraBaseOffsetZ:
			OptionItemSlider(changingContents_.lockOnCameraBaseOffsetZ, 0.1f, pad, keyboard);
			break;
		case Option::OptionItem::LockOnCameraSideOffset:
			OptionItemSlider(changingContents_.lockOnCameraSideOffset, 0.1f, pad, keyboard);
			break;
		case Option::OptionItem::IsChangeCameraButtonHold:
			OptionItemButton(changingContents_.isChangeCameraButtonHold, pad, keyboard);
			break;
		case Option::OptionItem::MainCameraType:
			CameraTypeSlider(changingContents_.mainCameraType, pad, keyboard);
			break;
		default:
			break;
		}

		//設定画面を終了
		if (pad.Button[PAD_BUTTON_START].trigger || keyboard.keys[DIK_ESCAPE].trigger) {
			menuEaseTime_ = 0.0f;
			state_ = OptionState::Closing;
		}
		break;
	case Option::OptionState::Closing:
		if (menuEaseTime_ < kMaxMenuEaseTime) {
			menuEaseTime_ += kFPS;
			if (menuEaseTime_ >= kMaxMenuEaseTime) {
				menuEaseTime_ = kMaxMenuEaseTime;
				isEnd_ = true;
			}
		}

		//更新処理
		for (int i = 0; i < optionItemSprites_.size(); ++i) {
			optionItemSprites_[i]->SetPosition(optionItemSpritePositions_[i] + Easing::EaseIn({}, Vector2{ 0.0f,1280 }, menuEaseTime_ / kMaxMenuEaseTime));
		}
		break;
	default:
		break;
	}

	//更新処理
	for (const auto& sprite : optionItemSprites_) {
		sprite->Update();
	}
}

void Option::Draw() {
	switch (state_)
	{
	case Option::OptionState::Opening:

		break;
	case Option::OptionState::Open:
		for (const auto& sprite : optionItemSprites_) {
			sprite->Draw2D();
		}

		break;
	case Option::OptionState::Closing:
		break;
	default:
		break;
	}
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

}

void Option::MoveCursor() {
	switch (selectedOptionCategory_)
	{
	case Option::OptionCategory::Camera:
		break;
	default:
		break;
	}
}

template <typename T>
void Option::OptionItemSlider(T& optionItem, T value, Pad pad, Keyboard keyboard)  const {

	if (pad.Button[PAD_BUTTON_RIGHT].trigger || (pad.Button[PAD_BUTTON_RIGHT].hold && keyHoldTime_ > 60) ||
		keyboard.keys[DIK_RIGHT].trigger || (keyboard.keys[DIK_RIGHT].hold && keyHoldTime_ > 60) ||
		keyboard.keys[DIK_D].trigger || (keyboard.keys[DIK_D].hold && keyHoldTime_ > 60)) {

		optionItem += value;
	} else if (pad.Button[PAD_BUTTON_LEFT].trigger || (pad.Button[PAD_BUTTON_LEFT].hold && keyHoldTime_ > 60) ||
		keyboard.keys[DIK_LEFT].trigger || (keyboard.keys[DIK_LEFT].hold && keyHoldTime_ > 60) ||
		keyboard.keys[DIK_A].trigger || (keyboard.keys[DIK_A].hold && keyHoldTime_ > 60)) {

		optionItem += value;
	}
}

void Option::OptionItemButton(int& optionItem, Pad pad, Keyboard keyboard)  const {
	if (pad.Button[PAD_BUTTON_B].trigger ||
		keyboard.keys[DIK_X].trigger ||
		keyboard.keys[DIK_SPACE].trigger) {

		optionItem = 1 - optionItem;
	}
}

//カメラを選択する設定項目
void Option::CameraTypeSlider(GameCamera::CameraType optionItem, Pad pad, Keyboard keyboard)  const {

	if (pad.Button[PAD_BUTTON_RIGHT].trigger || (pad.Button[PAD_BUTTON_RIGHT].hold && keyHoldTime_ > 60) ||
		keyboard.keys[DIK_RIGHT].trigger || (keyboard.keys[DIK_RIGHT].hold && keyHoldTime_ > 60) ||
		keyboard.keys[DIK_D].trigger || (keyboard.keys[DIK_D].hold && keyHoldTime_ > 60)) {

		optionItem = GameCamera::CameraType(int(optionItem) + 1);

		if (int(optionItem) > GameCamera::CameraType::WideViewCamera) {
			optionItem = GameCamera::CameraType::LockOnCamera;
		}
	} else if (pad.Button[PAD_BUTTON_LEFT].trigger || (pad.Button[PAD_BUTTON_LEFT].hold && keyHoldTime_ > 60) ||
		keyboard.keys[DIK_LEFT].trigger || (keyboard.keys[DIK_LEFT].hold && keyHoldTime_ > 60) ||
		keyboard.keys[DIK_A].trigger || (keyboard.keys[DIK_A].hold && keyHoldTime_ > 60)) {

		optionItem = GameCamera::CameraType(int(optionItem) - 1);

		if (int(optionItem) < GameCamera::CameraType::LockOnCamera) {
			optionItem = GameCamera::CameraType::WideViewCamera;
		}
	}
}

void Option::Open() {
	menuEaseTime_ = 0.0f;
	state_ = OptionState::Opening;
	isEnd_ = false;
}