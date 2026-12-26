#include "samples.h"

static const unsigned char rgbrgb_ani[] = {
#embed "../samples/rgbrgb.ani"
};
static const unsigned char rgbrgb_avifs[] = {
#embed "../samples/rgbrgb.avifs"
};
static const unsigned char rgbrgb_gif[] = {
#embed "../samples/rgbrgb.gif"
};
static const unsigned char rgbrgb_png[] = {
#embed "../samples/rgbrgb.png"
};
static const unsigned char rgbrgb_webp[] = {
#embed "../samples/rgbrgb.webp"
};
static const unsigned char sample_avif[] = {
#embed "../samples/sample.avif"
};
static const unsigned char sample_bmp[] = {
#embed "../samples/sample.bmp"
};
static const unsigned char sample_cur[] = {
#embed "../samples/sample.cur"
};
static const unsigned char sample_ico[] = {
#embed "../samples/sample.ico"
};
static const unsigned char sample_jpg[] = {
#embed "../samples/sample.jpg"
};
static const unsigned char sample_jxl[] = {
#embed "../samples/sample.jxl"
};
static const unsigned char sample_pcx[] = {
#embed "../samples/sample.pcx"
};
static const unsigned char sample_png[] = {
#embed "../samples/sample.png"
};
static const unsigned char sample_pnm[] = {
#embed "../samples/sample.pnm"
};
static const unsigned char sample_qoi[] = {
#embed "../samples/sample.qoi"
};
static const unsigned char sample_tga[] = {
#embed "../samples/sample.tga"
};
static const unsigned char sample_tif[] = {
#embed "../samples/sample.tif"
};
static const unsigned char sample_webp[] = {
#embed "../samples/sample.webp"
};
static const unsigned char sample_xcf[] = {
#embed "../samples/sample.xcf"
};
static const unsigned char sample_xpm[] = {
#embed "../samples/sample.xpm"
};
static const unsigned char svg_bmp[] = {
#embed "../samples/svg.bmp"
};
static const unsigned char svg_svg[] = {
#embed "../samples/svg.svg"
};

SDL_IOStream *openSample(const char *name)
{
    static const struct { const char *name; const void *bytes; size_t size; } files[] = {
        {"rgbrgb.ani", rgbrgb_ani, sizeof(rgbrgb_ani)},
        {"rgbrgb.avifs", rgbrgb_avifs, sizeof(rgbrgb_avifs)},
        {"rgbrgb.gif", rgbrgb_gif, sizeof(rgbrgb_gif)},
        {"rgbrgb.png", rgbrgb_png, sizeof(rgbrgb_png)},
        {"rgbrgb.webp", rgbrgb_webp, sizeof(rgbrgb_webp)},
        {"sample.avif", sample_avif, sizeof(sample_avif)},
        {"sample.bmp", sample_bmp, sizeof(sample_bmp)},
        {"sample.cur", sample_cur, sizeof(sample_cur)},
        {"sample.ico", sample_ico, sizeof(sample_ico)},
        {"sample.jpg", sample_jpg, sizeof(sample_jpg)},
        {"sample.jxl", sample_jxl, sizeof(sample_jxl)},
        {"sample.pcx", sample_pcx, sizeof(sample_pcx)},
        {"sample.png", sample_png, sizeof(sample_png)},
        {"sample.pnm", sample_pnm, sizeof(sample_pnm)},
        {"sample.qoi", sample_qoi, sizeof(sample_qoi)},
        {"sample.tga", sample_tga, sizeof(sample_tga)},
        {"sample.tif", sample_tif, sizeof(sample_tif)},
        {"sample.webp", sample_webp, sizeof(sample_webp)},
        {"sample.xcf", sample_xcf, sizeof(sample_xcf)},
        {"sample.xpm", sample_xpm, sizeof(sample_xpm)},
        {"svg.bmp", svg_bmp, sizeof(svg_bmp)},
        {"svg.svg", svg_svg, sizeof(svg_svg)},
    };
    for (size_t i = 0; i < SDL_arraysize(files); ++i) {
        if (SDL_strcmp(files[i].name, name) == 0) {
            return SDL_IOFromConstMem(files[i].bytes, files[i].size);
        }
    }
    return NULL;
}
