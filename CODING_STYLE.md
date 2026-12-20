# Coding style

reVC follows the same style as FLlib. Formatting is enforced by the `.clang-format`
file in the repository root, so run clang-format on every file you change
(Visual Studio: **Edit > Advanced > Format Document**, or `Ctrl+K, Ctrl+D`).

```cpp
#pragma once
#include <cstdint>

#include "Vector.h"

class CExample
{
public:
	CExample(uint32_t id, float speed)
		: m_Id(id), m_Speed(speed)
	{
	}

	void Update(float timeStep);

	inline uint32_t GetId() const { return m_Id; }
	bool IsMoving() const { return m_Speed > 0.0f; }

	static CExample* Find(uint32_t id);
private:
	uint32_t m_Id = 0;
	float m_Speed = 0.0f;
	CVector* m_Target = nullptr;

	static uint32_t s_Count;
};

void CExample::Update(float timeStep)
{
	if (m_Target == nullptr)
		return;

	for (int32_t i = 0; i < 4; i++)
	{
		if (m_Speed > 1.0f)
		{
			m_Speed -= timeStep;
		}
		else
		{
			m_Speed = 0.0f;
		}
	}

	switch (m_Id)
	{
		case 0:
		{
			Stop();
			break;
		}
		default:
			break;
	}
}
```

## Layout

* Indent with **tabs** (4 wide).
* Braces go on their **own line** for classes, structs, enums, functions and control statements (`if`, `else`, `for`, `while`, `switch`, `case`).
* `namespace Foo {` keeps the brace on the same line, and its contents are indented.
* The return type stays on the **same line** as the function name: `void CPed::Update()`.
* `public:` / `private:` line up with the `class` keyword.
* One space after control keywords: `if (x)`, `for (...)`, `while (...)`, `switch (...)`. No space after a function name: `Update()`.
* A single statement after `if`/`for`/`while` may go without braces, but always on its own line.
* Only short inline member functions in a class body may be written on one line.
* Keep lines under 160 columns.
* Constructor initializer lists start on a new line with `: `.

## Types

* Use the `<cstdint>` types: `int8_t`, `uint8_t`, `int16_t`, `uint16_t`, `int32_t`, `uint32_t`, `int64_t`, `uint64_t`, `intptr_t`, `uintptr_t`.
* Don't use `unsigned`, `__int16`, or Win32 types (`BYTE`, `WORD`, `DWORD`, ...) outside Win32-specific code.
* Don't use `char` for anything but actual characters; use `int8_t`, `uint8_t` or `bool`.
* `wchar` (UCS-2 text) and `bool8` / `bool16` / `bool32` (sized booleans for save data) stay as they are.
* Use `nullptr`, never `NULL` or `0` for pointers.
* Pointers and references stick to the type: `CPed* ped`, `const CVector& pos`.
* Use `#pragma once` instead of include guards.
* Write empty parameter lists as `()`, not `(void)`.
* Use `static constexpr` for constants that belong to a class.

## Naming

* Classes and structs: `PascalCase`. Existing game classes keep their `C` prefix (`CPed`, `CVehicle`); new code that isn't part of the game's own class hierarchy doesn't need it.
* Functions and methods: `PascalCase` (`Update`, `GetTimeStep`, `SetVSync`).
* Member variables: `m_` prefix + `PascalCase` (`m_Speed`, `m_Target`).
* Static members: `s_` prefix + `PascalCase` (`s_Count`).
* Local variables and parameters: `camelCase` (`timeStep`, `fbWidth`).
* Public fields of plain data structs: `PascalCase` without a prefix (`Position`, `Color`).
* Macros and enum values: `UPPER_CASE`.

Existing reversed code still uses the original Hungarian-style names (`m_fSpeed`, `m_nCount`, `ms_aInstances`).
Leave them as they are unless you are rewriting that code anyway; renaming them is a separate, deliberate change.

## Includes

* Never reorder existing `#include` lines: reVC depends on their order (`common.h` must come first in every `.cpp`).
* Group standard headers first, then vendor headers, then project headers, separated by a blank line.

## Content

* Don't use magic numbers where the original game would have had an enum or similar.
Even if you don't know the exact meaning, `FOOBAR_TYPE_4` is better than `4`.
* Don't paste raw decompiler output; make it read like normal code.
* Write fixes and changes directly into the code; there are no feature switches any more (`config.h` only holds pool and limit sizes). Leave a short comment when a fix changes original game behaviour.
* reVC only targets Windows x64 with OpenGL (librw + GLFW) and OpenAL. Don't add code for other platforms or renderers.
