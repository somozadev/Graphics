# Renderer shaders

The playground sets `RendererDesc::shaderDir` using its private CMake definition
`SOMINE_RENDERER_SHADER_DIR`. Other hosts supply their own path to this directory.

- `unlit.vert` transforms positions with projection × view × model.
- `unlit.frag` uses the shared object color. **Face colors** assigns a color to each
  consecutive pair of triangles, matching the procedural cube's index order.

Use GLSL `#version 410 core`. Save changes and click **Reload Shaders**.
If compilation or linking fails, fix the error and reload again.
