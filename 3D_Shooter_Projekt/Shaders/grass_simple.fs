#version 330 core

in vec2 TexCoord;

out vec4 FragColor;

uniform sampler2D grassTexture;
uniform vec3 lightDir;

void main() {
    vec4 tex = texture(grassTexture, TexCoord);
    
    if(tex.a < 0.5) discard;
    
    // ?????? ?????????? ??? ?????
    float lightIntensity = max(dot(vec3(0,1,0), normalize(-lightDir)), 0.0);
    float ambient = 0.5;
    float totalLight = ambient + (1.0 - ambient) * lightIntensity;
    
    vec3 color = tex.rgb * totalLight;
    FragColor = vec4(color, tex.a);
}
