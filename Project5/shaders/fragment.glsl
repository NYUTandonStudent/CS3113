#version 330

uniform sampler2D texture0;
uniform vec2 lightPosition;

in vec2 fragTexCoord;
in vec2 fragPosition;

out vec4 finalColor;

// Adjustable attenuation parameters
const float LINEAR_TERM    = 0.00003; // linear term
const float QUADRATIC_TERM = 0.00003; // quadratic term
const float MIN_BRIGHTNESS = 0.80;    // avoid total darkness

float attenuate(float distance, float linearTerm, float quadraticTerm)
{
    float attenuation = 1.0 / (1.0 +
                               linearTerm * distance +
                               quadraticTerm * distance * distance);

    return max(attenuation, MIN_BRIGHTNESS);
}

void main()
{
    vec4 color = texture(texture0, fragTexCoord);

    // Apply lighting only when Pac-Man is moving, excluding the gameplay information at the top-left
    if (lightPosition.x != 0.0 && fragPosition.x >= 237.5)
    {
        float distance = distance(lightPosition, fragPosition);
        float brightness = attenuate(distance, LINEAR_TERM, QUADRATIC_TERM);
        finalColor = vec4(color.rgb * brightness, color.a);
    }
    else
    {
        finalColor = color;
    }
}