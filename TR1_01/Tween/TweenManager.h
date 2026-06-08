#pragma once

#include "Tween.h"
#include "Tweener.h"
#include "Sequence.h"
#include <vector>
#include <memory>
#include <functional>


class TweenManager {
public: // 静的メンバ関数

	// インスタンス取得
	static TweenManager *GetInstance();


	// Sequence登録 -------------------------------------------------------

	// 空の Sequence を生成して登録する
	static Sequence &ToSequence();

	// Sequence をムーブして登録する
	static Sequence &ToSequence(Sequence &&seq);

	// Sequence をコピーして登録する（元の Sequence は保持される）
	static Sequence &ToSequence(const Sequence &seq);

	// -------------------------------------------------------------------


	// Tweener登録 --------------------------------------------------------

	// メンバ関数ポインタ版
	template <typename Obj, typename T>
	static Tweener<T> &To(Obj *obj, T(Obj:: *getter)() const, void(Obj:: *setter)(ParamType<T>), ParamType<T> endValue, float duration);

	/// std::function版
	template<typename T>
	static Tweener<T> &To(std::function<T()> getter, std::function<void(ParamType<T>)> setter, ParamType<T> endValue, float duration);

	// Tweenerコピー版
	template<typename T>
	static Tweener<T> &To(Tweener<T> tweener);

	// -------------------------------------------------------------------


	// Tweener生成 --------------------------------------------------------

	// メンバ関数ポインタ版
	template<typename Obj, typename T>
	static Tweener<T> Create(Obj *obj, T(Obj:: *getter)() const, void(Obj:: *setter)(ParamType<T>), ParamType<T> endValue, float duration);

	// std::function版
	template<typename T>
	static Tweener<T> Create(std::function<T()> getter, std::function<void(ParamType<T>)> setter, ParamType<T> endValue, float duration);

	// -------------------------------------------------------------------


public: // メンバ関数

	void UpdateAll(float deltaTime);


private: // メンバ変数

	std::vector<std::unique_ptr<TweenBase>> tweens{};


private: // メンバ関数

	TweenManager() = default;
	~TweenManager() = default;
	TweenManager(const TweenManager &) = delete;
	TweenManager &operator=(const TweenManager &) = delete;

};



// inline func ====================================================================================

inline TweenManager *TweenManager::GetInstance() {
	static TweenManager instance;
	return &instance;
}


// sequence register -----------------------------------------------------

inline Sequence &TweenManager::ToSequence() {
	auto seq = std::make_unique<Sequence>();
	auto &ref = *seq;

	GetInstance()->tweens.push_back(std::move(seq));

	return ref;
}


inline Sequence &TweenManager::ToSequence(Sequence &&seq) {
	auto ptr = std::make_unique<Sequence>(std::move(seq));
	auto &ref = *ptr;

	GetInstance()->tweens.push_back(std::move(ptr));

	return ref;
}


inline Sequence &TweenManager::ToSequence(const Sequence &seq) {
	const TweenBase &base = seq;
	auto ptr = base.Clone();
	auto &ref = static_cast<Sequence &>(*ptr);

	GetInstance()->tweens.push_back(std::move(ptr));

	return ref;
}

// ----------------------------------------------------- sequence register



// tweener register ------------------------------------------------------

template<typename Obj, typename T>
inline Tweener<T> &TweenManager::To(Obj *obj, T(Obj:: *getter)() const, void(Obj:: *setter)(ParamType<T>), ParamType<T> endValue, float duration) {
	return To<T>(Tweener<T>(
		[obj, getter]() { return (obj->*getter)(); },
		[obj, setter](ParamType<T> v) { (obj->*setter)(v); },
		endValue,
		duration
	));
}


template<typename T>
inline Tweener<T> &TweenManager::To(std::function<T()> getter, std::function<void(ParamType<T>)> setter, ParamType<T> endValue, float duration) {
	return To(Tweener<T>(getter, setter, endValue, duration));
}


template<typename T>
inline Tweener<T> &TweenManager::To(Tweener<T> tweener) {
	auto ptr = std::make_unique<Tweener<T>>(std::move(tweener));
	auto &ref = *ptr;

	GetInstance()->tweens.push_back(std::move(ptr));

	return ref;
}

// ------------------------------------------------------ tweener register



// tweener create --------------------------------------------------------

template<typename Obj, typename T>
inline Tweener<T> TweenManager::Create(Obj *obj, T(Obj:: *getter)() const, void(Obj:: *setter)(ParamType<T>), ParamType<T> endValue, float duration) {
	return Tweener<T>(
		[obj, getter]() { return (obj->*getter)(); },
		[obj, setter](ParamType<T> v) { (obj->*setter)(v); },
		endValue,
		duration
	);
}


template<typename T>
inline Tweener<T> TweenManager::Create(std::function<T()> getter, std::function<void(ParamType<T>)> setter, ParamType<T> endValue, float duration) {
	return Tweener<T>(getter, setter, endValue, duration);
}

// -------------------------------------------------------- tweener create



inline void TweenManager::UpdateAll(float deltaTime) {
	const size_t count = tweens.size();
	for (size_t i = 0; i < count; i++) {
		if (!tweens[i]->IsActive() || !tweens[i]->IsPlaying()) {
			continue;
		}

		tweens[i]->Update(deltaTime);
	}

	std::erase_if(tweens, [](const auto &tween) {
		return !tween->IsActive();
	});
}

// ==================================================================================== inline func