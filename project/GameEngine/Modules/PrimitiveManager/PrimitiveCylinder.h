#pragma once
#include <wrl.h>
#include <vector>
#include "ModelData.h"
#include <d3d12.h>
#include <string>
#include "VertexData.h"
#include "AnimationInterpolation.h"
#include "Offset.h"
#include "DirectXCommon/DirectXCommon.h"
#include "TextureManager/TextureManager.h"
#include "Camera/Camera.h"
#include "Material.h"

//モデル
class PrimitiveCylinder {
private:
	static std::unique_ptr<PrimitiveCylinder> instance;

	DirectXCommon* dxCommon_ = nullptr;

	//頂点リソース
	Microsoft::WRL::ComPtr<ID3D12Resource> vertexResource_;
	//頂点バッファビュー
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView_{};
	//頂点リソースデータ
	ObjectVertexData* vertexData_ = nullptr;

	//インデックス数
	uint32_t indexCount_;
	//インデックスリソース
	Microsoft::WRL::ComPtr<ID3D12Resource> indexResource_;
	//インデックスバッファビュー
	D3D12_INDEX_BUFFER_VIEW indexBufferView_{};
	//インデックスデータ
	uint32_t* indexData_ = nullptr;

	//テクスチャ番号
	uint32_t textureIndex_;

	std::weak_ptr<Camera> camera_;
public:
	~PrimitiveCylinder();

	//初期値
	void Initialize(std::weak_ptr<Camera> camera, DirectXCommon* dxCommon, uint32_t textureIndex = 0);

	//描画処理
	void Draw(SRT transform, Material material);
	void DrawBillBoard(SRT transform, Material material);

	void SetTextureIndex(uint32_t textureIndex) { textureIndex_ = textureIndex; }

	//頂点バッファビュー
	const D3D12_VERTEX_BUFFER_VIEW& GetVBV() { return vertexBufferView_; }
	//インデックスバッファビュー
	const D3D12_INDEX_BUFFER_VIEW& GetIBV() { return indexBufferView_; }
	//テクスチャ番号
	uint32_t GetTextureIndex() { return textureIndex_; }

	//インデックス数
	uint32_t GetIndexCount() { return indexCount_; }

	const std::weak_ptr<Camera> GetCamera() { return camera_; }

};