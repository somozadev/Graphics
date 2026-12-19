#version 410 core
out vec4 o_color;
uniform vec4 u_color;
uniform bool u_debugFaceColors;

void main()
{
    if (!u_debugFaceColors)
    {
        o_color = u_color;
        return;
    }
    vec3 colors[6] = vec3[](
    vec3(1.0, 0.2, 0.2),
    vec3(0.2, 1.0, 0.2),
    vec3(0.2, 0.2, 1.0),
    vec3(1.0, 1.0, 0.2),
    vec3(1.0, 0.2, 1.0),
    vec3(0.2, 1.0, 1.0)
    );

    int face = gl_PrimitiveID / 2;
    o_color = vec4(colors[face % 6], 1.0);
}