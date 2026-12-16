# C++ code style

Formatting: [.clang-format](../../.clang-format), clang-format 23.1.1.
Naming: [.clang-tidy](../../.clang-tidy).

## Layout

- Indent with 4 spaces, no tabs.
- Line length is at most 120 characters.
- Opening and closing braces go on their own lines.
- `if`, loops and function bodies are not collapsed into one line.
- Contents of a namespace are indented.
- `public:`, `protected:` and `private:` are aligned with `class` / `struct`.
- `case` labels are aligned with `switch`.
- Definitions are separated by one empty line.
- `template <...>` goes on its own line, above the class or function.
- No more than one empty line in a row.
- Namespaces end with a `// namespace name` comment.
- `*` and `&` stick to the name: `Type *ptr`, `const Type &ref`.
- Include order is kept as written.

## Naming

| Entity | Style | Example |
|---|---|---|
| Class, struct, type alias, enum | `PascalCase` | `RenderSystem` |
| Enum value | `PascalCase` | `RenderPass::Opaque` |
| Template parameter | `PascalCase` | `typename AssetType` |
| Function, method | `camelCase` | `submitScene` |
| Local variable, parameter | `camelCase` | `cameraPosition` |
| Private member | `m_` + `camelCase` | `m_registry` |
| Static class member | `s_` + `camelCase` | `s_renderer` |
| Public struct member | `camelCase` | `indexCount` |
| Constant, `constexpr` | `k` + `PascalCase` | `kMaxUniformBlockSize` |
| Namespace | `lower_case` | `triple::game` |
| Macro | `UPPER_CASE` | `CORE_EXPORTS` |
