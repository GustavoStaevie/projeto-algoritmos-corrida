#ifndef rotatepoint
#define rotatepoint


/// função para girar um ponto p(x,y) ao redor do centro c(x,y)
Vector2 GetRotadedPoint(float px, float py, float cx, float cy, float angle)
{
    float radAngle = angle * DEG2RAD;
    float s = sin(radAngle);
    float c = cos(radAngle);

    px -= cx;
    py -= cy;

    //para girar:
    float Xnovo = (px * c) - (py * s);
    float Ynovo = (px * s) + (py * c);

    return (Vector2)
    {
        cx + Xnovo, cy + Ynovo
    };
}

#endif // rotatepoint
