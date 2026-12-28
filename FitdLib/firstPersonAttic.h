// Moveis do sotao (AITD1, andar 0, sala 0), que no jogo original sao so pintura.
// Posicoes tiradas das colisoes e das cameras de ETAGE00.
// Usa firstPersonQuad e firstPersonColor, de main.cpp. Y negativo = para cima.
#pragma once

static void fpQ(float x0, float y0, float z0, float x1, float y1, float z1,
                float x2, float y2, float z2, float x3, float y3, float z3, int color)
{
    const float q[4][3] = { { x0, y0, z0 }, { x1, y1, z1 }, { x2, y2, z2 }, { x3, y3, z3 } };
    firstPersonQuad(q, color);
}

// caixa com tres tons: frente/fundo, laterais e topo
static void fpBox(float x1, float x2, float y1, float y2, float z1, float z2, int front, int side, int top)
{
    fpQ(x1, y1, z1, x2, y1, z1, x2, y2, z1, x1, y2, z1, front);
    fpQ(x1, y1, z2, x2, y1, z2, x2, y2, z2, x1, y2, z2, firstPersonShade(front, 0.82f));
    fpQ(x1, y1, z1, x1, y1, z2, x1, y2, z2, x1, y2, z1, firstPersonShade(side, 0.75f));
    fpQ(x2, y1, z1, x2, y1, z2, x2, y2, z2, x2, y2, z1, side);
    fpQ(x1, y1, z1, x2, y1, z1, x2, y1, z2, x1, y1, z2, firstPersonShade(top, 1.15f));
}

static void fpPiano() // encostado na parede +Z, teclado virado para -Z
{
    int body = firstPersonColor(56, 34, 28), side = firstPersonColor(40, 24, 20);
    int top = firstPersonColor(76, 48, 38), black = firstPersonColor(14, 12, 12);
    int ivory = firstPersonColor(170, 170, 150), gold = firstPersonColor(190, 140, 60);

    fpBox(-7450, -5050, -2000, 0, 4450, 4980, body, side, top);     // gabinete
    fpBox(-7500, -5000, -2080, -2000, 4400, 5000, top, side, top);  // tampo
    fpBox(-7450, -5050, -950, -780, 4020, 4450, body, side, body);  // base do teclado
    fpBox(-7350, -5150, -975, -955, 4060, 4380, ivory, ivory, ivory);
    for (int i = 0; i < 25; i++) // teclas pretas
    {
        if (i % 7 == 2 || i % 7 == 6)
            continue;
        float x = -7320.f + i * 85.f;
        fpBox(x, x + 45, -1005, -978, 4190, 4380, black, black, black);
    }
    fpBox(-7450, -7300, -1080, -950, 4020, 4450, body, side, top);  // bracos
    fpBox(-5200, -5050, -1080, -950, 4020, 4450, body, side, top);
    fpBox(-7420, -7280, -780, 0, 4060, 4200, body, side, top);      // pes
    fpBox(-5220, -5080, -780, 0, 4060, 4200, body, side, top);
    fpBox(-7150, -5350, -1800, -1250, 4430, 4450, side, side, top); // painel
    fpBox(-6950, -6850, -1650, -1500, 4400, 4430, gold, gold, gold);// castical
    fpBox(-5650, -5550, -1650, -1500, 4400, 4430, gold, gold, gold);
}

static void fpBarrel(float cx, float cz)
{
    int woodA = firstPersonColor(140, 76, 46), woodB = firstPersonColor(110, 56, 34);
    int hoop = firstPersonColor(140, 140, 124), lid = firstPersonColor(62, 34, 18);
    const float h[7] = { 0, -130, -220, -450, -680, -770, -900 };
    const float r[7] = { 205, 236, 244, 265, 244, 236, 205 };
    const int sides = 14;
    for (int s = 0; s < sides; s++)
    {
        float a = s * 6.2831853f / sides, b = (s + 1) * 6.2831853f / sides;
        float ca = cosf(a), sa = sinf(a), cb = cosf(b), sb = sinf(b);
        for (int k = 0; k < 6; k++)
        {
            float light = 0.78f + 0.3f * cosf(a - 4.2f) - (k == 5 ? 0.15f : 0.f);
            int color = firstPersonShade((k == 1 || k == 4) ? hoop : ((s & 1) ? woodA : woodB), light);
            fpQ(cx + ca * r[k], h[k], cz + sa * r[k], cx + cb * r[k], h[k], cz + sb * r[k],
                cx + cb * r[k + 1], h[k + 1], cz + sb * r[k + 1], cx + ca * r[k + 1], h[k + 1], cz + sa * r[k + 1], color);
        }
        fpQ(cx, -890, cz, cx + ca * 195, -890, cz + sa * 195, cx + cb * 195, -890, cz + sb * 195, cx, -890, cz, lid);
    }
}

static void fpBookshelf() // estante baixa, livros virados para +X e -X
{
    int wood = firstPersonColor(62, 34, 26), top = firstPersonColor(92, 54, 36);
    int books[4] = { firstPersonColor(120, 30, 46), firstPersonColor(46, 88, 82),
                     firstPersonColor(150, 120, 90), firstPersonColor(84, 40, 30) };
    fpBox(-1300, -100, -1000, -940, -5000, -2500, top, wood, top);
    fpBox(-1300, -100, -520, -470, -5000, -2500, wood, wood, top);
    fpBox(-1300, -100, -60, 0, -5000, -2500, wood, wood, top);
    fpBox(-1300, -100, -1000, 0, -5000, -4930, wood, wood, top);
    fpBox(-1300, -100, -1000, 0, -2570, -2500, wood, wood, top);
    fpBox(-760, -640, -940, -60, -4930, -2570, wood, wood, top); // fundo central
    int n = 0;
    for (float z = -4910.f; z < -2700.f; z += 135.f, n++)
    {
        for (int shelf = 0; shelf < 2; shelf++)
        {
            float base = shelf ? -60.f : -520.f;
            float height = 300.f + (float)((n * 7 + shelf * 3) % 4) * 35.f;
            int c = books[(n + shelf * 2 + n / 3) % 4];
            fpBox(-1220, -780, base - height, base, z, z + 115, c, c, c);
            fpBox(-620, -180, base - height, base, z, z + 115, c, c, c);
        }
    }
}

static void fpCrate(float x1, float x2, float y1, float z1, float z2)
{
    int board = firstPersonColor(96, 62, 46), dark = firstPersonColor(66, 40, 30);
    int frame = firstPersonColor(122, 82, 58);
    fpBox(x1 + 30, x2 - 30, y1 + 30, 0, z1 + 30, z2 - 30, board, dark, board);
    for (int i = 0; i <= 1; i++)
    {
        float y = i ? y1 : -90.f;
        fpBox(x1, x2, y, y + 90, z1, z1 + 40, frame, frame, frame);
        fpBox(x1, x2, y, y + 90, z2 - 40, z2, frame, frame, frame);
        fpBox(x1, x1 + 40, y, y + 90, z1, z2, frame, frame, frame);
        fpBox(x2 - 40, x2, y, y + 90, z1, z2, frame, frame, frame);
    }
    for (float x = x1; x <= x2 - 70; x += (x2 - x1 - 70) / 4) // ripas
    {
        fpBox(x, x + 70, y1, 0, z1, z1 + 20, dark, dark, frame);
        fpBox(x, x + 70, y1, 0, z2 - 20, z2, dark, dark, frame);
    }
}

static void fpCoveredFurniture() // movel com lencol
{
    int wood = firstPersonColor(70, 30, 24), edge = firstPersonColor(130, 82, 56);
    int sheetA = firstPersonColor(150, 150, 136), sheetB = firstPersonColor(112, 112, 102);
    int sheetT = firstPersonColor(170, 170, 156);
    const float x1 = -5000, x2 = -4000, z1 = -4000, z2 = -3000, top = -1090;
    fpBox(x1 + 60, x2 - 60, top + 80, 0, z1 + 60, z2 - 60, wood, wood, wood);
    fpBox(x1 + 40, x1 + 100, top, 0, z1 + 40, z1 + 100, edge, edge, edge);
    fpBox(x2 - 100, x2 - 40, top, 0, z1 + 40, z1 + 100, edge, edge, edge);
    fpBox(x1 + 40, x1 + 100, top, 0, z2 - 100, z2 - 40, edge, edge, edge);
    fpBox(x2 - 100, x2 - 40, top, 0, z2 - 100, z2 - 40, edge, edge, edge);
    fpQ(x1, top, z1, x2, top, z1, x2, top, z2, x1, top, z2, sheetT);
    const float drop[6] = { 300, 620, 380, 760, 420, 340 };
    for (int i = 0; i < 5; i++) // barra irregular do lencol
    {
        float a = i / 5.f, b = (i + 1) / 5.f;
        float xa = x1 + (x2 - x1) * a, xb = x1 + (x2 - x1) * b;
        float za = z1 + (z2 - z1) * a, zb = z1 + (z2 - z1) * b;
        int c = (i & 1) ? sheetA : sheetB;
        fpQ(xa, top, z1, xb, top, z1, xb, top + drop[i + 1], z1 - 15, xa, top + drop[i], z1 - 15, c);
        fpQ(xa, top, z2, xb, top, z2, xb, top + drop[5 - i - 1], z2 + 15, xa, top + drop[5 - i], z2 + 15, c);
        fpQ(x1, top, za, x1, top, zb, x1 - 15, top + drop[i + 1], zb, x1 - 15, top + drop[i], za, c);
        fpQ(x2, top, za, x2, top, zb, x2 + 15, top + drop[5 - i - 1], zb, x2 + 15, top + drop[5 - i], za, c);
    }
}

static void fpCabinet() // caixa alta escura com tachas
{
    int body = firstPersonColor(66, 30, 24), side = firstPersonColor(50, 22, 18);
    int top = firstPersonColor(96, 50, 36), stud = firstPersonColor(120, 90, 70);
    fpBox(-4000, -3100, -1450, 0, -4300, -3700, body, side, top);
    for (float y = -1350.f; y < -50.f; y += 220.f)
    {
        fpBox(-3960, -3915, y, y + 45, -3700, -3685, stud, stud, stud);
        fpBox(-3185, -3140, y, y + 45, -3700, -3685, stud, stud, stud);
        fpBox(-3100, -3085, y, y + 45, -4260, -4215, stud, stud, stud);
        fpBox(-3100, -3085, y, y + 45, -3785, -3740, stud, stud, stud);
    }
}

static void fpTable() // mesa com toalha verde
{
    int cloth = firstPersonColor(20, 80, 58), fold = firstPersonColor(10, 58, 42);
    int top = firstPersonColor(28, 96, 70);
    fpBox(2500, 4500, -800, -250, -5000, -4200, cloth, fold, top);
    for (float x = 2560.f; x < 4450.f; x += 260.f)
        fpBox(x, x + 90, -760, -250, -4200, -4185, fold, fold, fold);
    int wood = firstPersonColor(60, 32, 20);
    for (int i = 0; i < 4; i++)
    {
        float x = (i & 1) ? 4350.f : 2550.f, z = (i & 2) ? -4350.f : -4950.f;
        fpBox(x, x + 100, -250, 0, z, z + 100, wood, wood, wood);
    }
}

static void fpChair() // encosto do lado +Z, assento virado para a mesa
{
    int wood = firstPersonColor(96, 52, 16), dark = firstPersonColor(66, 34, 10);
    int light = firstPersonColor(150, 100, 70);
    fpBox(3300, 3380, -1200, 0, -4080, -4000, wood, dark, light);
    fpBox(3620, 3700, -1200, 0, -4080, -4000, wood, dark, light);
    fpBox(3300, 3380, -580, 0, -4400, -4320, wood, dark, light);
    fpBox(3620, 3700, -580, 0, -4400, -4320, wood, dark, light);
    fpBox(3300, 3700, -640, -570, -4400, -4000, wood, dark, light); // assento
    for (int i = 0; i < 3; i++)
    {
        float y = -1160.f + i * 180.f;
        fpBox(3380, 3620, y, y + 80, -4065, -4015, wood, dark, light);
    }
}

static void fpCoveredPanel() // peca grande com pano verde, junto a parede +X
{
    int wood = firstPersonColor(72, 30, 22), top = firstPersonColor(110, 48, 34);
    int a = firstPersonColor(62, 100, 92), b = firstPersonColor(44, 74, 70);
    fpBox(6700, 7500, -1500, 0, -5000, 500, wood, wood, top);
    int n = 0;
    for (float z = -4900.f; z < 350.f; z += 250.f, n++)
        fpQ(6690, -1400, z, 6690, -1400, z + 250, 6560, -40, z + 250, 6560, -40, z, (n % 3 == 0) ? b : a);
}

static void fpRugAndTrapdoor(const float rug[4][2], const float trap[4][2])
{
    int border = firstPersonColor(44, 58, 48), field = firstPersonColor(112, 80, 66);
    int motif = firstPersonColor(74, 70, 58), hole = firstPersonColor(22, 12, 10);
    int frame = firstPersonColor(48, 26, 18), ladder = firstPersonColor(70, 74, 64);

    // tapete: borda, miolo e desenho em quadriculado
    auto at = [](const float c[4][2], float u, float v, float* out) {
        for (int k = 0; k < 2; k++)
            out[k] = (c[0][k] * (1 - u) + c[1][k] * u) * (1 - v) + (c[3][k] * (1 - u) + c[2][k] * u) * v;
    };
    auto patch = [&](const float c[4][2], float u0, float u1, float v0, float v1, float y, int color) {
        float a[2], b[2], d[2], e[2];
        at(c, u0, v0, a); at(c, u1, v0, b); at(c, u1, v1, d); at(c, u0, v1, e);
        fpQ(a[0], y, a[1], b[0], y, b[1], d[0], y, d[1], e[0], y, e[1], color);
    };
    patch(rug, 0, 1, 0, 1, -20, border);
    patch(rug, 0.05f, 0.95f, 0.1f, 0.9f, -45, field);
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 4; j++)
            if ((i + j) & 1)
                patch(rug, 0.1f + i * 0.08f, 0.14f + i * 0.08f, 0.18f + j * 0.17f, 0.3f + j * 0.17f, -70, motif);

    // alcapao aberto
    patch(trap, -0.07f, 1.07f, -0.07f, 1.07f, -20, frame);
    patch(trap, 0, 1, 0, 1, -45, hole);
    for (int i = 0; i < 4; i++)
        patch(trap, 0.1f + i * 0.22f, 0.18f + i * 0.22f, 0.04f, 0.45f, -70, ladder);
}

// true se esta colisao ja e desenhada por um modelo, ou se e um bloqueio invisivel
static bool fpAtticSkip(float x1, float x2, float z1, float z2)
{
    static const float list[][4] = {
        { -7500, -5000, 4000, 5000 },  // piano
        { 2500, 3000, 4400, 4900 }, { 1100, 1600, 4500, 5000 }, { 1800, 2300, 4300, 4800 }, // barris
        { -1300, -100, -5000, -2500 }, // estante
        { -4000, -2900, -3700, -2800 },// caixote
        { -5000, -4000, -4000, -3000 },// lencol
        { -4000, -3100, -4300, -3700 },// caixa alta
        { 2500, 4500, -5000, -4200 },  // mesa
        { 3300, 3700, -4400, -4000 },  // cadeira
        { -700, 800, 5000, 5300 },     // peitoril (desenhado por fpWindowWall)
        { 6500, 7500, -5000, 500 },    // pano verde
        { 4500, 5600, -5000, -4500 }, { -100, 2500, -5000, -4200 }, { 1600, 3000, 4400, 5000 }, // invisiveis
    };
    for (const auto& b : list)
        if (x1 == b[0] && x2 == b[1] && z1 == b[2] && z2 == b[3])
            return true;
    return false;
}

// sombra no chao: uma borda suave e um miolo mais escuro
static void fpShadow(float x1, float x2, float z1, float z2)
{
    int soft = firstPersonColor(62, 44, 34), core = firstPersonColor(34, 22, 18);
    fpQ(x1 - 180, -28, z1 - 180, x2 + 180, -28, z1 - 180, x2 + 180, -28, z2 + 180, x1 - 180, -28, z2 + 180, soft);
    fpQ(x1 - 40, -55, z1 - 40, x2 + 40, -55, z1 - 40, x2 + 40, -55, z2 + 40, x1 - 40, -55, z2 + 40, core);
}

// pedaco de parede com as mesmas faixas de tom do resto (colunas de 400, 5 alturas)
static void fpWallPiece(float x1, float x2, float y1, float y2, float z, float floorY, float ceilingY)
{
    int colorA = firstPersonColor(98, 58, 62), colorB = firstPersonColor(82, 46, 52);
    const float light[5] = { 0.76f, 0.92f, 1.02f, 0.97f, 0.83f }; // do teto ao chao
    const float band = (floorY - ceilingY) / 5.f;
    int column = 0;
    for (float x = -700.f; x < x2; x += 375.f, column++)
    {
        float xa = x > x1 ? x : x1;
        float xb = x + 375.f < x2 ? x + 375.f : x2;
        if (xb <= xa)
            continue;
        for (int r = 0; r < 5; r++)
        {
            float top = ceilingY + band * r, bottom = top + band;
            float ya = top > y1 ? top : y1;
            float yb = bottom < y2 ? bottom : y2;
            if (yb > ya)
                fpQ(xa, ya, z, xb, ya, z, xb, yb, z, xa, yb, z,
                    firstPersonShade((column & 1) ? colorA : colorB, light[r]));
        }
    }
}

// a janela e o objeto 7 do jogo: modelo 5 = inteira, modelo 6 = quebrada pela criatura
static bool fpIsWholeWindow(const tObject* actor)
{
    return g_gameId == AITD1 && g_currentFloor == 0 && actor->indexInWorld == 7 && actor->bodyNum == 5;
}

static bool fpWindowIsWhole()
{
    return ListWorldObjets[7].body == 5;
}

// medidas do modelo original: 4 vidros iguais, de 550 x 400
static const float fpPaneX[2][2] = { { -650, -100 }, { 100, 650 } };
static const float fpPaneY[2][2] = { { -1900, -1500 }, { -1300, -900 } };
static const float fpGlassZ = 5040;

// moldura chanfrada em volta dos 4 vidros; zRim = borda de fora do chanfro
static void fpWindowFrame(float zRim)
{
    const float z = fpGlassZ;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
        {
            const float X1 = i ? 0.f : -750.f, X2 = X1 + 750.f, Y1 = j ? -1400.f : -2000.f, Y2 = Y1 + 600.f;
            const float x1 = fpPaneX[i][0], x2 = fpPaneX[i][1], y1 = fpPaneY[j][0], y2 = fpPaneY[j][1];
            fpQ(X1, Y1, zRim, X2, Y1, zRim, x2, y1, z, x1, y1, z, 45); // cores do modelo original
            fpQ(X1, Y2, zRim, X2, Y2, zRim, x2, y2, z, x1, y2, z, 42);
            fpQ(X1, Y1, zRim, X1, Y2, zRim, x1, y2, z, x1, y1, z, 43);
            fpQ(X2, Y1, zRim, X2, Y2, zRim, x2, y2, z, x2, y1, z, 40);
        }
}

// parede em volta da janela, moldura e vidros
static void fpWindowWall(float floorY, float ceilingY)
{
    const int glass = firstPersonColor(22, 34, 30), dark = firstPersonColor(60, 32, 38);
    const bool whole = fpWindowIsWhole();

    // lado de dentro; o vao vai de -700 a 750 (a parede do jogo termina em -700)
    fpWallPiece(-700, 800, ceilingY, -2000, 5000, floorY, ceilingY);
    fpWallPiece(750, 800, -2000, -800, 5000, floorY, ceilingY);
    fpWallPiece(-700, 800, -800, floorY, 5000, floorY, ceilingY);

    if (firstPersonIsPlayer())
    {
        if (whole)
        {
            // um pouco para fora da parede, para a moldura aparecer inteira dos dois lados
            const float rim = 4940;
            fpWindowFrame(rim);
            fpQ(-750, -2000, rim, 750, -2000, rim, 750, -2000, 5000, -750, -2000, 5000, 40);
            fpQ(-750, -800, rim, 750, -800, rim, 750, -800, 5000, -750, -800, 5000, 40);
            fpQ(-750, -2000, rim, -750, -800, rim, -750, -800, 5000, -750, -2000, 5000, 40);
            fpQ(750, -2000, rim, 750, -800, rim, 750, -800, 5000, 750, -2000, 5000, 40);
            for (int i = 0; i < 2; i++)
                for (int j = 0; j < 2; j++)
                    fpQ(fpPaneX[i][0], fpPaneY[j][0], fpGlassZ, fpPaneX[i][1], fpPaneY[j][0], fpGlassZ,
                        fpPaneX[i][1], fpPaneY[j][1], fpGlassZ, fpPaneX[i][0], fpPaneY[j][1], fpGlassZ, glass);
        }
        else // quebrada: so a noite atras dos pedacos
        {
            fpQ(-700, -2000, 5120, 750, -2000, 5120, 750, -800, 5120, -700, -800, 5120, glass);
            fpQ(-700, -2000, 5000, 750, -2000, 5000, 750, -2000, 5120, -700, -2000, 5120, dark);
        }
        return;
    }

    // lado de fora: a parede tem 300 de grossura, com um vao simetrico de -700 a 700
    fpWallPiece(-700, 800, ceilingY, -1950, 5300, floorY, ceilingY);
    fpWallPiece(700, 800, -1950, -850, 5300, floorY, ceilingY);
    fpWallPiece(-700, 800, -850, floorY, 5300, floorY, ceilingY);
    fpQ(-700, -1950, 5160, 700, -1950, 5160, 700, -1950, 5300, -700, -1950, 5300, dark);
    fpQ(-700, -850, 5160, 700, -850, 5160, 700, -850, 5300, -700, -850, 5300, dark);
    fpQ(700, -1950, 5160, 700, -850, 5160, 700, -850, 5300, 700, -1950, 5300, dark);
    if (whole)
        fpWindowFrame(5160);
}

// vidro visto de fora: um tom esverdeado leve e dois reflexos em diagonal
static void fpWindowGlass()
{
    if (!fpWindowIsWhole())
        return;
    const int tint = firstPersonColor(110, 140, 135), shine = firstPersonColor(210, 225, 220);
    const float z = fpGlassZ;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
        {
            const float x1 = fpPaneX[i][0], x2 = fpPaneX[i][1], y1 = fpPaneY[j][0], y2 = fpPaneY[j][1];
            const float pane[4][3] = { { x1, y1, z }, { x2, y1, z }, { x2, y2, z }, { x1, y2, z } };
            firstPersonQuad(pane, tint, 0.28f);
            const float streak[2][2] = { { 230, 90 }, { 370, 35 } }; // inicio e largura
            for (const auto& s : streak)
            {
                const float a = x1 + s[0], b = a + s[1], slant = 200;
                const float q[4][3] = { { a, y1, z + 2 }, { b, y1, z + 2 }, { b - slant, y2, z + 2 }, { a - slant, y2, z + 2 } };
                firstPersonQuad(q, shine, 0.22f);
            }
        }
}

static void fpDrawAttic(const float rug[4][2], const float trap[4][2], float floorY, float ceilingY)
{
    fpShadow(-7450, -5050, 4450, 4980); // piano
    fpShadow(2580, 2920, 4480, 4820);   // barris
    fpShadow(1180, 1520, 4580, 4920);
    fpShadow(1880, 2220, 4380, 4720);
    fpShadow(-1300, -100, -5000, -2500);// estante
    fpShadow(-4000, -2900, -3700, -2800);
    fpShadow(-5000, -4000, -4000, -3000);
    fpShadow(-4000, -3100, -4300, -3700);
    fpShadow(2550, 4450, -4950, -4300); // mesa
    fpShadow(6700, 7450, -4950, 450);
    fpWindowWall(floorY, ceilingY);
    fpPiano();
    fpBarrel(2750, 4650);
    fpBarrel(1350, 4750);
    fpBarrel(2050, 4550);
    fpBookshelf();
    fpCrate(-4000, -2900, -970, -3700, -2800);
    fpCoveredFurniture();
    fpCabinet();
    fpTable();
    fpChair();
    fpCoveredPanel();
    fpRugAndTrapdoor(rug, trap);
}
