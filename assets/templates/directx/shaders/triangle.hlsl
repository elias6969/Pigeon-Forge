// Triangle for {{PROJECT_NAME}}.
// VSMain and PSMain are the entry points the renderer compiles.

struct VsIn {
    float3 position : POSITION;
    float3 color : COLOR;
};

struct VsOut {
    float4 position : SV_POSITION;
    float3 color : COLOR;
};

VsOut VSMain(VsIn input) {
    VsOut output;
    output.position = float4(input.position, 1.0);
    output.color = input.color;
    return output;
}

float4 PSMain(VsOut input) : SV_TARGET {
    return float4(input.color, 1.0);
}
