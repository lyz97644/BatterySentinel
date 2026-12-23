#include "ui_brand.h"

namespace batterysentinel_ui {

/* ============================================================================
 * BatterySentinel brand emblem v2 — "LYZ · Leo Sentinel"
 *
 * Concept (owner: Leo / LYZ, product: 电量哨兵 BatterySentinel):
 *   shield      -> Sentinel (守护 / 哨兵)
 *   battery     -> Battery (电量)
 *   "L" glyph   -> Leo / LYZ shared initial; the foot is cut on a diagonal so
 *                  the stroke also reads as a "Z" kick
 *   bolt        -> charging energy; its two prongs fork like a "Y"
 *
 * Reference grid: 256 x 256. Emblem center (128,128), outer radius 116.
 * ========================================================================== */

static constexpr float kEmblemRefX = 128.0f;
static constexpr float kEmblemRefY = 128.0f;
static constexpr float kEmblemRefR = 116.0f;

/* Bolt (lightning) anchor and half-extents on the 256 grid. */
static constexpr float kBoltX = 166.0f;
static constexpr float kBoltY = 72.0f;
static constexpr float kBoltRX = 26.0f;
static constexpr float kBoltRY = 32.0f;

/* Emblem placement inside the 760x240 wordmark grid (scale + translate).
 * The emblem keeps its full 256-grid size so the shield dominates the lockup;
 * the LYZ letters are deliberately smaller and vertically centered. */
static constexpr float kWmEmblemScale = 1.0f;
static constexpr float kWmEmblemTX = 0.0f;
static constexpr float kWmEmblemTY = 0.0f;

static inline D2D1_MATRIX_3X2_F MultiplyMatrix(const D2D1_MATRIX_3X2_F &a, const D2D1_MATRIX_3X2_F &b) {
    D2D1_MATRIX_3X2_F r = {};
    r._11 = a._11 * b._11 + a._12 * b._21;
    r._12 = a._11 * b._12 + a._12 * b._22;
    r._21 = a._21 * b._11 + a._22 * b._21;
    r._22 = a._21 * b._12 + a._22 * b._22;
    r._31 = a._31 * b._11 + a._32 * b._21 + b._31;
    r._32 = a._31 * b._12 + a._32 * b._22 + b._32;
    return r;
}

static inline D2D1_MATRIX_3X2_F MatrixTransformRotateScale(
    float cx, float cy, float scale, float deg
) {
    float rad = deg * 0.017453292519943295f;
    float c = cosf(rad) * scale;
    float s = sinf(rad) * scale;
    D2D1_MATRIX_3X2_F m = {};
    m._11 = c;  m._12 = s;
    m._21 = -s; m._22 = c;
    m._31 = cx - cx * c + cy * s;
    m._32 = cy - cx * s - cy * c;
    return m;
}

static void CreateBrandLinearBrush(
    ID2D1RenderTarget *rt,
    float x1, float y1,
    float x2, float y2,
    const D2D1_GRADIENT_STOP *stops,
    UINT32 stop_count,
    float alpha,
    ComPtr<ID2D1LinearGradientBrush> &out
) {
    ComPtr<ID2D1GradientStopCollection> col;
    if (FAILED(rt->CreateGradientStopCollection(
            stops, stop_count, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, col.Put()))) {
        return;
    }
    D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES lg = { MakePt(x1, y1), MakePt(x2, y2) };
    D2D1_BRUSH_PROPERTIES bp = { ClampF(alpha, 0.0f, 1.0f), MatrixIdentity() };
    rt->CreateLinearGradientBrush(&lg, &bp, col.Get(), out.Put());
}

static void CreateSolid(ID2D1RenderTarget *rt, D2D1_COLOR_F col, ComPtr<ID2D1SolidColorBrush> &out) {
    rt->CreateSolidColorBrush(col, out.Put());
}

/* Shield silhouette on the 256 grid (matches the app-icon SVG asset). */
static bool BuildShieldGeometry(ID2D1Factory *factory, ComPtr<ID2D1PathGeometry> &out) {
    if (!factory || FAILED(factory->CreatePathGeometry(out.Put()))) return false;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(out->Open(sink.Put()))) return false;

    sink->BeginFigure(MakePt(128.0f, 12.0f), D2D1_FIGURE_BEGIN_FILLED);
    sink->AddLine(MakePt(30.0f, 47.0f));
    sink->AddLine(MakePt(30.0f, 119.0f));
    {
        D2D1_BEZIER_SEGMENT seg = { MakePt(30.0f, 171.0f), MakePt(69.0f, 219.0f), MakePt(128.0f, 244.0f) };
        sink->AddBezier(&seg);
    }
    {
        D2D1_BEZIER_SEGMENT seg = { MakePt(187.0f, 219.0f), MakePt(226.0f, 171.0f), MakePt(226.0f, 119.0f) };
        sink->AddBezier(&seg);
    }
    sink->AddLine(MakePt(226.0f, 47.0f));
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    return SUCCEEDED(sink->Close());
}

/* "L" monogram: Leo / LYZ. The foot ends in a diagonal cut reading as a "Z" kick. */
static bool BuildMonogramGeometry(ID2D1Factory *factory, ComPtr<ID2D1PathGeometry> &out) {
    if (!factory || FAILED(factory->CreatePathGeometry(out.Put()))) return false;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(out->Open(sink.Put()))) return false;

    sink->BeginFigure(MakePt(102.0f, 124.0f), D2D1_FIGURE_BEGIN_FILLED);
    sink->AddLine(MakePt(126.0f, 124.0f));
    sink->AddLine(MakePt(126.0f, 156.0f));
    sink->AddLine(MakePt(158.0f, 156.0f));
    sink->AddLine(MakePt(142.0f, 172.0f));
    sink->AddLine(MakePt(102.0f, 172.0f));
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    return SUCCEEDED(sink->Close());
}

/* Lightning bolt (brand mark): distinct from any upstream polar star. */
static bool BuildBoltGeometry(
    ID2D1Factory *factory,
    float sx, float sy,
    float rx, float ry,
    float kx, float ky,
    ComPtr<ID2D1PathGeometry> &out
) {
    if (!factory || FAILED(factory->CreatePathGeometry(out.Put()))) return false;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(out->Open(sink.Put()))) return false;

    sink->BeginFigure(MakePt(sx + kx * 0.35f, sy - ry), D2D1_FIGURE_BEGIN_FILLED);
    sink->AddLine(MakePt(sx - rx * 0.85f, sy + ky * 0.10f));
    sink->AddLine(MakePt(sx - kx * 0.05f, sy + ky * 0.10f));
    sink->AddLine(MakePt(sx - kx * 0.45f, sy + ry));
    sink->AddLine(MakePt(sx + rx * 0.90f, sy - ky * 0.15f));
    sink->AddLine(MakePt(sx + kx * 0.20f, sy - ky * 0.15f));
    sink->AddLine(MakePt(sx + kx * 0.35f, sy - ry));
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    return SUCCEEDED(sink->Close());
}

static void RenderBolt(
    ID2D1Factory *factory,
    ID2D1RenderTarget *rt,
    float sx, float sy,
    float rx, float ry,
    float kx, float ky,
    D2D1_COLOR_F fill_col,
    D2D1_COLOR_F glow_col,
    bool has_glow,
    float progress,
    float alpha,
    const D2D1_MATRIX_3X2_F &base_xf
) {
    float p = ClampF(progress, 0.0f, 1.0f);
    if (p <= 0.01f) return;

    float star_a = alpha;
    float star_scale = 1.0f;
    float star_deg = 0.0f;
    if (p < 0.999f) {
        if (p < 0.60f) {
            float k = EaseOutCubic(p / 0.60f);
            star_a *= ClampF(p / 0.60f, 0.0f, 1.0f);
            star_scale = LerpF(0.15f, 1.12f, k);
            star_deg = LerpF(-35.0f, 3.0f, k);
        } else {
            float k = EaseOutCubic((p - 0.60f) / 0.40f);
            star_scale = LerpF(1.12f, 1.0f, k);
            star_deg = LerpF(3.0f, 0.0f, k);
        }
    }

    ComPtr<ID2D1PathGeometry> star_geom;
    if (!BuildBoltGeometry(factory, sx, sy, rx, ry, kx, ky, star_geom)) return;

    if (p < 0.999f) {
        D2D1_MATRIX_3X2_F anim_xf = MatrixTransformRotateScale(sx, sy, star_scale, star_deg);
        rt->SetTransform(MultiplyMatrix(anim_xf, base_xf));
    }

    if (has_glow) {
        ComPtr<ID2D1SolidColorBrush> gb;
        glow_col.a *= (star_a * 0.35f);
        CreateSolid(rt, glow_col, gb);
        if (gb) {
            ComPtr<ID2D1StrokeStyle> rjoin;
            D2D1_STROKE_STYLE_PROPERTIES sp = {};
            sp.lineJoin = D2D1_LINE_JOIN_ROUND;
            sp.miterLimit = 2.0f;
            factory->CreateStrokeStyle(sp, nullptr, 0, rjoin.Put());
            rt->DrawGeometry(star_geom.Get(), gb.Get(), ry * 0.08f, rjoin.Get());
        }
    }

    ComPtr<ID2D1SolidColorBrush> sb;
    fill_col.a *= star_a;
    CreateSolid(rt, fill_col, sb);
    if (sb) {
        rt->FillGeometry(star_geom.Get(), sb.Get());
    }

    if (p < 0.999f) {
        rt->SetTransform(base_xf);
    }
}

/* Draw the emblem on the already-applied 256-grid transform.
 * mono = true renders a single-ink variant for the taskbar (shield outline only,
 * no battery frame, thicker strokes). */
static void DrawEmblemCore(
    ID2D1Factory *factory,
    ID2D1RenderTarget *rt,
    bool is_dark,
    bool mono,
    D2D1_COLOR_F ink,
    float progress,
    float alpha,
    const D2D1_MATRIX_3X2_F &base_xf
) {
    if (!factory || !rt) return;
    const float p = ClampF(progress, 0.0f, 1.0f);
    const float eased = EaseOutCubic(p);
    if (eased <= 0.01f) return;

    ComPtr<ID2D1PathGeometry> shield;
    if (!BuildShieldGeometry(factory, shield)) return;

    if (mono) {
        ComPtr<ID2D1SolidColorBrush> ib;
        ink.a *= alpha;
        CreateSolid(rt, ink, ib);
        if (!ib) return;

        ComPtr<ID2D1StrokeStyle> round_join;
        D2D1_STROKE_STYLE_PROPERTIES sp = {};
        sp.lineJoin = D2D1_LINE_JOIN_ROUND;
        sp.miterLimit = 2.0f;
        factory->CreateStrokeStyle(sp, nullptr, 0, round_join.Put());
        rt->DrawGeometry(shield.Get(), ib.Get(), 16.0f, round_join.Get());

        ComPtr<ID2D1PathGeometry> mono_glyph;
        if (BuildMonogramGeometry(factory, mono_glyph)) {
            rt->FillGeometry(mono_glyph.Get(), ib.Get());
        }

        RenderBolt(factory, rt, kBoltX, kBoltY, kBoltRX, kBoltRY, 4.0f, 5.0f,
                   ink, ink, false, p, alpha, base_xf);
        return;
    }

    (void)ink;

    /* Shield body: light metal on dark UI, deep navy on light UI. */
    static const D2D1_GRADIENT_STOP kDarkShieldStops[3] = {
        { 0.00f, HexColor(0xFFFFFF, 1.0f) },
        { 0.55f, HexColor(0xD7DEE9, 1.0f) },
        { 1.00f, HexColor(0x97A3B8, 1.0f) }
    };
    static const D2D1_GRADIENT_STOP kLightShieldStops[3] = {
        { 0.00f, HexColor(0x2B4A73, 1.0f) },
        { 0.55f, HexColor(0x1B2E4B, 1.0f) },
        { 1.00f, HexColor(0x101B2E, 1.0f) }
    };
    ComPtr<ID2D1LinearGradientBrush> shield_brush;
    CreateBrandLinearBrush(
        rt,
        128.0f, 12.0f, 128.0f, 244.0f,
        is_dark ? kDarkShieldStops : kLightShieldStops,
        3,
        alpha * eased,
        shield_brush
    );
    if (shield_brush) {
        rt->FillGeometry(shield.Get(), shield_brush.Get());
    }

    /* Battery frame + terminal + "L" monogram. */
    D2D1_COLOR_F glyph_col = is_dark ? HexColor(0x101B2E, 1.0f) : HexColor(0x5EEAD4, 1.0f);
    glyph_col.a *= alpha * eased;
    ComPtr<ID2D1SolidColorBrush> gb;
    CreateSolid(rt, glyph_col, gb);
    if (gb) {
        D2D1_ROUNDED_RECT cell = MakeRoundedRect(MakeRect(70.0f, 116.0f, 178.0f, 184.0f), 16.0f, 16.0f);
        rt->DrawRoundedRectangle(cell, gb.Get(), 12.0f);
        rt->FillRoundedRectangle(MakeRoundedRect(MakeRect(182.0f, 134.0f, 194.0f, 166.0f), 5.0f, 5.0f), gb.Get());

        ComPtr<ID2D1PathGeometry> glyph;
        if (BuildMonogramGeometry(factory, glyph)) {
            rt->FillGeometry(glyph.Get(), gb.Get());
        }
    }

    /* Charging bolt. */
    D2D1_COLOR_F bolt_col = is_dark ? HexColor(0x0EA5E9, 1.0f) : HexColor(0xFACC15, 1.0f);
    bolt_col.a *= alpha;
    RenderBolt(factory, rt, kBoltX, kBoltY, kBoltRX, kBoltRY, 4.0f, 5.0f,
               bolt_col, HexColor(0x5CEEFF, 0.30f), is_dark, p, alpha, base_xf);
}

/* "LYZ" wordmark letters as stroke paths on the 760x240 wordmark grid. */
static void DrawMonogramLetters(
    ID2D1Factory *factory,
    ID2D1RenderTarget *rt,
    ID2D1Brush *brush,
    float stroke_w,
    float progress
) {
    float p = ClampF(progress, 0.0f, 1.0f);
    if (p < 0.01f || !factory || !rt || !brush) return;

    ComPtr<ID2D1PathGeometry> geom;
    if (FAILED(factory->CreatePathGeometry(geom.Put()))) return;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(geom->Open(sink.Put()))) return;

    struct Seg { float x0, y0, x1, y1; };
    static const Seg kSegs[] = {
        /* L (Leo / LYZ) */
        { 276.0f, 76.0f, 276.0f, 180.0f },
        { 276.0f, 180.0f, 366.0f, 180.0f },
        /* Y */
        { 396.0f, 76.0f, 446.0f, 128.0f },
        { 496.0f, 76.0f, 446.0f, 128.0f },
        { 446.0f, 128.0f, 446.0f, 180.0f },
        /* Z */
        { 526.0f, 76.0f, 626.0f, 76.0f },
        { 626.0f, 76.0f, 526.0f, 180.0f },
        { 526.0f, 180.0f, 626.0f, 180.0f }
    };
    const int kCount = static_cast<int>(sizeof(kSegs) / sizeof(kSegs[0]));

    /* Letters write in sequence: L -> Y -> Z, each stroke growing from its start. */
    const float per_letter = 1.0f / 3.0f;
    for (int i = 0; i < kCount; ++i) {
        const int letter = i < 2 ? 0 : (i < 5 ? 1 : 2);
        const float local = ClampF((p - static_cast<float>(letter) * per_letter) / per_letter, 0.0f, 1.0f);
        if (local <= 0.0f) continue;
        const Seg &s = kSegs[i];
        sink->BeginFigure(MakePt(s.x0, s.y0), D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddLine(MakePt(LerpF(s.x0, s.x1, local), LerpF(s.y0, s.y1, local)));
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
    }

    if (SUCCEEDED(sink->Close())) {
        ComPtr<ID2D1StrokeStyle> round_join;
        D2D1_STROKE_STYLE_PROPERTIES sp = {};
        sp.startCap = D2D1_CAP_STYLE_ROUND;
        sp.endCap = D2D1_CAP_STYLE_ROUND;
        sp.dashCap = D2D1_CAP_STYLE_ROUND;
        sp.lineJoin = D2D1_LINE_JOIN_ROUND;
        sp.miterLimit = 10.0f;
        factory->CreateStrokeStyle(sp, nullptr, 0, round_join.Put());
        rt->DrawGeometry(geom.Get(), brush, stroke_w, round_join.Get());
    }
}

void DrawBatterySentinelWordmark(
    ID2D1Factory *factory,
    ID2D1RenderTarget *rt,
    const D2D1_RECT_F &bounds,
    bool is_dark,
    float progress,
    float alpha
) {
    if (!factory || !rt || alpha <= 0.01f) return;

    float bw = bounds.right - bounds.left;
    float bh = bounds.bottom - bounds.top;
    if (bw <= 4.0f || bh <= 4.0f) return;

    /* Ink bounds on the wordmark grid: x=[30..626], y=[12..244] */
    constexpr float kMinX = 30.0f;
    constexpr float kMinY = 12.0f;
    constexpr float kInkW = 596.0f;
    constexpr float kInkH = 232.0f;

    float sx = bw / kInkW;
    float sy = bh / kInkH;
    float scale = (sx < sy) ? sx : sy;
    if (scale <= 0.001f) return;

    float draw_h = kInkH * scale;
    float ox = bounds.left;
    float oy = bounds.top + (bh - draw_h) * 0.5f;

    D2D1_MATRIX_3X2_F prev_xf = {};
    rt->GetTransform(&prev_xf);

    D2D1_MATRIX_3X2_F svg_xf = {};
    svg_xf._11 = scale;
    svg_xf._22 = scale;
    svg_xf._31 = ox - kMinX * scale;
    svg_xf._32 = oy - kMinY * scale;
    D2D1_MATRIX_3X2_F combined_xf = MultiplyMatrix(svg_xf, prev_xf);

    float p = ClampF(progress, 0.0f, 1.0f);

    /* 1. Emblem (shield + battery + "L" + bolt) on its own scaled sub-grid. */
    D2D1_MATRIX_3X2_F emblem_local = {};
    emblem_local._11 = kWmEmblemScale;
    emblem_local._22 = kWmEmblemScale;
    emblem_local._31 = kWmEmblemTX;
    emblem_local._32 = kWmEmblemTY;
    D2D1_MATRIX_3X2_F emblem_xf = MultiplyMatrix(emblem_local, combined_xf);
    rt->SetTransform(emblem_xf);
    DrawEmblemCore(factory, rt, is_dark, false, MakeColor(0.0f, 0.0f, 0.0f, 0.0f), p, alpha, emblem_xf);

    /* 2. "LYZ" monogram letters */
    rt->SetTransform(combined_xf);
    static const D2D1_GRADIENT_STOP kDarkTextStops[2] = {
        { 0.00f, HexColor(0xE6ECF5, 1.0f) },
        { 1.00f, HexColor(0xBAC4D4, 1.0f) }
    };
    static const D2D1_GRADIENT_STOP kLightTextStops[2] = {
        { 0.00f, HexColor(0x1E293B, 1.0f) },
        { 1.00f, HexColor(0x0F172A, 1.0f) }
    };
    ComPtr<ID2D1LinearGradientBrush> text_brush;
    CreateBrandLinearBrush(
        rt,
        276.0f, 72.0f, 276.0f, 184.0f,
        is_dark ? kDarkTextStops : kLightTextStops,
        2,
        alpha,
        text_brush
    );
    if (text_brush) {
        /* Guarantee a crisp stroke weight at compact header scale. */
        float stroke_w = 1.12f / scale;
        if (stroke_w < 14.0f) stroke_w = 14.0f;
        if (stroke_w > 18.0f) stroke_w = 18.0f;
        DrawMonogramLetters(factory, rt, text_brush.Get(), stroke_w,
                            ClampF((p - 0.15f) / 0.85f, 0.0f, 1.0f));
    }

    rt->SetTransform(prev_xf);
}

void DrawBatterySentinelLogo(
    ID2D1Factory *factory,
    ID2D1RenderTarget *rt,
    float cx,
    float cy,
    float radius,
    bool is_dark,
    bool compact_tray,
    float progress,
    float alpha
) {
    if (!factory || !rt || radius <= 1.0f || alpha <= 0.01f) return;

    float p = ClampF(progress, 0.0f, 1.0f);

    D2D1_MATRIX_3X2_F prev_xf = {};
    rt->GetTransform(&prev_xf);

    float scale = radius / kEmblemRefR;
    D2D1_MATRIX_3X2_F svg_xf = {};
    svg_xf._11 = scale;
    svg_xf._22 = scale;
    svg_xf._31 = cx - kEmblemRefX * scale;
    svg_xf._32 = cy - kEmblemRefY * scale;
    D2D1_MATRIX_3X2_F combined_xf = MultiplyMatrix(svg_xf, prev_xf);
    rt->SetTransform(combined_xf);

    if (compact_tray) {
        D2D1_COLOR_F ink = is_dark ? HexColor(0xFFFFFF, 0.98f * alpha) : HexColor(0x141416, 0.96f * alpha);
        DrawEmblemCore(factory, rt, is_dark, true, ink, p, alpha, combined_xf);
    } else {
        DrawEmblemCore(factory, rt, is_dark, false, MakeColor(0.0f, 0.0f, 0.0f, 0.0f), p, alpha, combined_xf);
    }

    rt->SetTransform(prev_xf);
}

} /* namespace batterysentinel_ui */
