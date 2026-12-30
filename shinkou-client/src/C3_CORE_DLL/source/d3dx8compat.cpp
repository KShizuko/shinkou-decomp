#include "d3dx8compat.h"
#include <wincodec.h>
#include <stdio.h>
#include <vector>

namespace
{
    struct ShinkouImage
    {
        UINT width, height, mipLevels;
        D3DFORMAT format;
        D3DFORMAT infoFormat;
        std::vector<BYTE> xbyte;
        D3DXIMAGE_FILEFORMAT fileFormat;
        bool compressed;
        std::vector<DWORD> argb;
        std::vector<BYTE> blocks;
        std::vector<size_t> levelOffset, levelSize;
        ShinkouImage() : width(0), height(0), mipLevels(1), format(D3DFMT_UNKNOWN), infoFormat(D3DFMT_UNKNOWN), fileFormat(D3DXIFF_FORCE_DWORD), compressed(false) {}
    };

    inline WORD RdW(const BYTE* p) { return (WORD) (p[0] | (p[1] << 8)); }
    inline DWORD RdD(const BYTE* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((DWORD) p[3] << 24); }

    inline UINT DxtLevelSize(UINT w, UINT h, UINT blockBytes)
    {
        UINT bw = (w + 3) / 4, bh = (h + 3) / 4;
        if (bw == 0) bw = 1;
        if (bh == 0) bh = 1;
        return bw * bh * blockBytes;
    }

    D3DFORMAT MaskedFormat(DWORD bits, DWORD flags, DWORD rm, DWORD gm, DWORD bm, DWORD am)
    {
        const bool alpha = (flags & 0x1) != 0;
        if (bits == 32 && rm == 0x00FF0000 && gm == 0x0000FF00 && bm == 0x000000FF)
            return alpha && am == 0xFF000000 ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8;
        if (bits == 16 && rm == 0xF800 && gm == 0x07E0 && bm == 0x001F)
            return D3DFMT_R5G6B5;
        if (bits == 16 && rm == 0x7C00 && gm == 0x03E0 && bm == 0x001F)
            return alpha ? D3DFMT_A1R5G5B5 : D3DFMT_X1R5G5B5;
        if (bits == 16 && rm == 0x0F00 && gm == 0x00F0 && bm == 0x000F)
            return alpha ? D3DFMT_A4R4G4B4 : D3DFMT_X4R4G4B4;
        if (bits == 24 && rm == 0xFF0000 && gm == 0x00FF00 && bm == 0x0000FF)
            return D3DFMT_R8G8B8;
        return D3DFMT_UNKNOWN;
    }

    inline BYTE Expand(DWORD v, DWORD mask)
    {
        if (!mask) return 0xFF;
        DWORD shift = 0, bits = 0;
        while (!((mask >> shift) & 1)) shift++;
        DWORD m = mask >> shift;
        while (m & 1) { bits++; m >>= 1; }
        DWORD x = (v & mask) >> shift;
        return (BYTE) (bits >= 8 ? x >> (bits - 8) : (x * 255) / ((1u << bits) - 1));
    }

    bool DecodeDDS(const BYTE* p, UINT n, ShinkouImage& img)
    {
        if (n < 128 || RdD(p) != 0x20534444 || RdD(p + 4) != 124)
            return false;
        const DWORD flags = RdD(p + 8);
        img.height = RdD(p + 12);
        img.width = RdD(p + 16);
        const DWORD mipCount = (flags & 0x20000) ? RdD(p + 28) : 0;
        const BYTE* pf = p + 76;
        const DWORD pfFlags = RdD(pf + 4), fourCC = RdD(pf + 8), bits = RdD(pf + 12);
        img.fileFormat = D3DXIFF_DDS;
        img.mipLevels = mipCount ? mipCount : 1;
        if (pfFlags & 0x4)
        {
            UINT blockBytes;
            switch (fourCC)
            {
            case D3DFMT_DXT1: blockBytes = 8; break;
            case D3DFMT_DXT2: case D3DFMT_DXT3: case D3DFMT_DXT4: case D3DFMT_DXT5: blockBytes = 16; break;
            default: return false;
            }
            img.format = (D3DFORMAT) fourCC;
            img.compressed = true;
            size_t off = 128;
            UINT w = img.width, h = img.height;
            for (UINT i = 0; i < img.mipLevels; i++)
            {
                size_t sz = DxtLevelSize(w, h, blockBytes);
                if (off + sz > n) { img.mipLevels = i; break; }
                img.levelOffset.push_back(off);
                img.levelSize.push_back(sz);
                off += sz;
                w = w > 1 ? w / 2 : 1;
                h = h > 1 ? h / 2 : 1;
            }
            if (img.mipLevels == 0) return false;
            img.blocks.assign(p + 128, p + off);
            for (size_t i = 0; i < img.levelOffset.size(); i++) img.levelOffset[i] -= 128;
            return true;
        }
        if (!(pfFlags & 0x40))
            return false;
        const DWORD rm = RdD(pf + 16), gm = RdD(pf + 20), bm = RdD(pf + 24), am = RdD(pf + 28);
        img.format = MaskedFormat(bits, pfFlags, rm, gm, bm, am);
        if (img.format == D3DFMT_UNKNOWN) return false;
        const UINT bpp = bits / 8, pitch = img.width * bpp;
        if (128 + (size_t) pitch * img.height > n) return false;
        img.mipLevels = 1;
        img.argb.resize((size_t) img.width * img.height);
        const bool hasA = (pfFlags & 0x1) && am;
        for (UINT y = 0; y < img.height; y++)
            for (UINT x = 0; x < img.width; x++)
            {
                const BYTE* s = p + 128 + (size_t) y * pitch + (size_t) x * bpp;
                DWORD v = 0;
                for (UINT k = 0; k < bpp; k++) v |= (DWORD) s[k] << (8 * k);
                BYTE a = hasA ? Expand(v, am) : 0xFF;
                img.argb[(size_t) y * img.width + x] = ((DWORD) a << 24) | ((DWORD) Expand(v, rm) << 16) | ((DWORD) Expand(v, gm) << 8) | Expand(v, bm);
            }
        return true;
    }

    bool DecodeTGA(const BYTE* p, UINT n, ShinkouImage& img)
    {
        if (n < 18) return false;
        const BYTE idLen = p[0], cmapType = p[1], type = p[2], bpp = p[16], desc = p[17];
        if (cmapType != 0 || (type != 2 && type != 10) || (bpp != 24 && bpp != 32))
            return false;
        img.width = RdW(p + 12);
        img.height = RdW(p + 14);
        if (!img.width || !img.height) return false;
        img.fileFormat = D3DXIFF_TGA;
        img.format = bpp == 32 ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8;
        if (bpp == 24) img.infoFormat = D3DFMT_R8G8B8;
        img.argb.resize((size_t) img.width * img.height);
        const bool topDown = (desc & 0x20) != 0;
        const UINT bytes = bpp / 8;
        const BYTE* s = p + 18 + idLen;
        const BYTE* end = p + n;
        size_t count = (size_t) img.width * img.height, i = 0;
        while (i < count)
        {
            UINT run = 1; bool rle = false;
            if (type == 10)
            {
                if (s >= end) return false;
                BYTE hdr = *s++;
                run = (hdr & 0x7F) + 1;
                rle = (hdr & 0x80) != 0;
            }
            DWORD px = 0;
            for (UINT r = 0; r < run && i < count; r++)
            {
                if (r == 0 || !rle)
                {
                    if (s + bytes > end) return false;
                    px = ((DWORD) (bytes == 4 ? s[3] : 0xFF) << 24) | ((DWORD) s[2] << 16) | ((DWORD) s[1] << 8) | s[0];
                    s += bytes;
                }
                UINT x = (UINT) (i % img.width), y = (UINT) (i / img.width);
                if (!topDown) y = img.height - 1 - y;
                img.argb[(size_t) y * img.width + x] = px;
                i++;
            }
        }
        return true;
    }

    bool DecodeBMP(const BYTE* p, UINT n, ShinkouImage& img)
    {
        if (n < 54 || p[0] != 'B' || p[1] != 'M') return false;
        const DWORD dataOff = RdD(p + 10), hdrSize = RdD(p + 14);
        if (hdrSize < 40) return false;
        const int w = (int) RdD(p + 18), hRaw = (int) RdD(p + 22);
        const WORD bpp = RdW(p + 28);
        const DWORD comp = RdD(p + 30);
        DWORD clrUsed = RdD(p + 46);
        if (w <= 0 || hRaw == 0 || comp != 0 || (bpp != 8 && bpp != 24 && bpp != 32))
            return false;
        const bool bottomUp = hRaw > 0;
        const UINT h = (UINT) (bottomUp ? hRaw : -hRaw);
        img.width = (UINT) w; img.height = h;
        img.fileFormat = D3DXIFF_BMP;
        img.format = D3DFMT_X8R8G8B8;
        if (bpp == 24) img.infoFormat = D3DFMT_R8G8B8;
        if (bpp == 32) img.xbyte.resize((size_t) w * h);
        const BYTE* pal = p + 14 + hdrSize;
        if (bpp == 8 && clrUsed == 0) clrUsed = 256;
        const UINT pitch = ((UINT) w * bpp / 8 + 3) & ~3u;
        if (dataOff + (size_t) pitch * h > n || (bpp == 8 && 14 + hdrSize + clrUsed * 4 > dataOff)) return false;
        img.argb.resize((size_t) w * h);
        for (UINT y = 0; y < h; y++)
        {
            const BYTE* row = p + dataOff + (size_t) (bottomUp ? h - 1 - y : y) * pitch;
            for (UINT x = 0; x < (UINT) w; x++)
            {
                DWORD px;
                if (bpp == 8)
                {
                    const BYTE* e = pal + (size_t) row[x] * 4;
                    px = row[x] < clrUsed ? (0xFF000000 | ((DWORD) e[2] << 16) | ((DWORD) e[1] << 8) | e[0]) : 0xFF000000;
                }
                else
                {
                    const BYTE* s = row + (size_t) x * bpp / 8;
                    px = 0xFF000000 | ((DWORD) s[2] << 16) | ((DWORD) s[1] << 8) | s[0];
                    if (bpp == 32) img.xbyte[(size_t) y * w + x] = s[3];
                }
                img.argb[(size_t) y * w + x] = px;
            }
        }
        return true;
    }

    struct ComScope
    {
        HRESULT hr;
        ComScope() { hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED); }
        ~ComScope() { if (SUCCEEDED(hr)) CoUninitialize(); }
    };

    template <class T> struct ComPtr
    {
        T* p;
        ComPtr() : p(0) {}
        ~ComPtr() { if (p) p->Release(); }
        T** operator&() { return &p; }
        T* operator->() { return p; }
    };

    bool DecodeWIC(const BYTE* p, UINT n, ShinkouImage& img)
    {
        ComScope com;
        ComPtr<IWICImagingFactory> factory;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_IWICImagingFactory, (void**) &factory)))
            return false;
        ComPtr<IWICStream> stream;
        if (FAILED(factory->CreateStream(&stream)) || FAILED(stream->InitializeFromMemory((BYTE*) p, n)))
            return false;
        ComPtr<IWICBitmapDecoder> decoder;
        if (FAILED(factory->CreateDecoderFromStream(stream.p, NULL, WICDecodeMetadataCacheOnDemand, &decoder)))
            return false;
        GUID container;
        img.fileFormat = D3DXIFF_FORCE_DWORD;
        if (SUCCEEDED(decoder->GetContainerFormat(&container)))
        {
            if (container == GUID_ContainerFormatJpeg) img.fileFormat = D3DXIFF_JPG;
            else if (container == GUID_ContainerFormatPng) img.fileFormat = D3DXIFF_PNG;
            else if (container == GUID_ContainerFormatBmp) img.fileFormat = D3DXIFF_BMP;
        }
        ComPtr<IWICBitmapFrameDecode> frame;
        if (FAILED(decoder->GetFrame(0, &frame))) return false;
        ComPtr<IWICFormatConverter> conv;
        if (FAILED(factory->CreateFormatConverter(&conv))) return false;
        if (FAILED(conv->Initialize(frame.p, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, NULL, 0.0, WICBitmapPaletteTypeCustom)))
            return false;
        if (FAILED(conv->GetSize(&img.width, &img.height)) || !img.width || !img.height) return false;
        img.argb.resize((size_t) img.width * img.height);
        if (FAILED(conv->CopyPixels(NULL, img.width * 4, img.width * img.height * 4, (BYTE*) &img.argb[0])))
            return false;
        bool anyAlpha = false;
        for (size_t i = 0; i < img.argb.size() && !anyAlpha; i++) anyAlpha = (img.argb[i] >> 24) != 0xFF;
        img.format = anyAlpha ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8;
        return true;
    }

    bool DecodeImage(const BYTE* p, UINT n, ShinkouImage& img)
    {
        if (n >= 4 && RdD(p) == 0x20534444) return DecodeDDS(p, n, img);
        if (n >= 2 && p[0] == 'B' && p[1] == 'M') return DecodeBMP(p, n, img);
        if (n >= 18 && p[1] == 0 && (p[2] == 2 || p[2] == 10)) return DecodeTGA(p, n, img);
        return DecodeWIC(p, n, img);
    }

    inline bool HasAlpha(D3DFORMAT f)
    {
        return f == D3DFMT_A8R8G8B8 || f == D3DFMT_A1R5G5B5 || f == D3DFMT_A4R4G4B4 || f == D3DFMT_A8 ||
               f == D3DFMT_A8R3G3B2 || f == D3DFMT_DXT1 || f == D3DFMT_DXT2 || f == D3DFMT_DXT3 || f == D3DFMT_DXT4 || f == D3DFMT_DXT5;
    }

    inline bool PutPixel(BYTE* d, D3DFORMAT f, DWORD px)
    {
        const DWORD a = px >> 24, r = (px >> 16) & 0xFF, g = (px >> 8) & 0xFF, b = px & 0xFF;
        switch (f)
        {
        case D3DFMT_A8R8G8B8: *(DWORD*) d = px; return true;
        case D3DFMT_X8R8G8B8: *(DWORD*) d = px & 0x00FFFFFF; return true;
        case D3DFMT_R5G6B5:   *(WORD*) d = (WORD) (((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)); return true;
        case D3DFMT_X1R5G5B5: *(WORD*) d = (WORD) (0x8000 | ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3)); return true;
        case D3DFMT_A1R5G5B5: *(WORD*) d = (WORD) (((a >> 7) << 15) | ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3)); return true;
        case D3DFMT_A4R4G4B4: *(WORD*) d = (WORD) (((a >> 4) << 12) | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4)); return true;
        default: return false;
        }
    }

    inline UINT BytesPerPixel(D3DFORMAT f)
    {
        switch (f)
        {
        case D3DFMT_A8R8G8B8: case D3DFMT_X8R8G8B8: return 4;
        case D3DFMT_R5G6B5: case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5: case D3DFMT_A4R4G4B4: return 2;
        default: return 0;
        }
    }

    inline DWORD Rgb565(WORD v)
    {
        DWORD r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
        return 0xFF000000 | ((r * 255 / 31) << 16) | ((g * 255 / 63) << 8) | (b * 255 / 31);
    }
    inline DWORD MixRgb(DWORD a, DWORD b, DWORD wa, DWORD wb)
    {
        DWORD d = wa + wb, out = 0xFF000000;
        for (int s = 0; s < 24; s += 8)
            out |= ((((a >> s) & 0xFF) * wa + ((b >> s) & 0xFF) * wb) / d) << s;
        return out;
    }
    void DecodeDxtBlock(const BYTE* b, D3DFORMAT fmt, DWORD out[16])
    {
        const BYTE* c = fmt == D3DFMT_DXT1 ? b : b + 8;
        const WORD c0 = RdW(c), c1 = RdW(c + 2);
        const DWORD idx = RdD(c + 4);
        DWORD col[4];
        col[0] = Rgb565(c0);
        col[1] = Rgb565(c1);
        bool threeColour = fmt == D3DFMT_DXT1 && c0 <= c1;
        if (threeColour) { col[2] = MixRgb(col[0], col[1], 1, 1); col[3] = 0; }
        else { col[2] = MixRgb(col[0], col[1], 2, 1); col[3] = MixRgb(col[0], col[1], 1, 2); }
        BYTE alpha[16];
        if (fmt == D3DFMT_DXT2 || fmt == D3DFMT_DXT3)
            for (int i = 0; i < 16; i++) alpha[i] = (BYTE) (((b[i / 2] >> ((i & 1) * 4)) & 0xF) * 17);
        else if (fmt == D3DFMT_DXT4 || fmt == D3DFMT_DXT5)
        {
            BYTE a[8];
            a[0] = b[0]; a[1] = b[1];
            if (a[0] > a[1]) for (int i = 1; i < 7; i++) a[i + 1] = (BYTE) (((7 - i) * a[0] + i * a[1]) / 7);
            else { for (int i = 1; i < 5; i++) a[i + 1] = (BYTE) (((5 - i) * a[0] + i * a[1]) / 5); a[6] = 0; a[7] = 255; }
            unsigned __int64 bits = 0;
            for (int i = 0; i < 6; i++) bits |= (unsigned __int64) b[2 + i] << (8 * i);
            for (int i = 0; i < 16; i++) alpha[i] = a[(bits >> (3 * i)) & 7];
        }
        else
            for (int i = 0; i < 16; i++) alpha[i] = 0xFF;
        for (int i = 0; i < 16; i++)
        {
            DWORD k = (idx >> (2 * i)) & 3;
            out[i] = (col[k] & 0x00FFFFFF) | ((DWORD) (threeColour && k == 3 ? 0 : alpha[i]) << 24);
        }
    }
    void DecompressToArgb(ShinkouImage& img)
    {
        const UINT blockBytes = img.format == D3DFMT_DXT1 ? 8 : 16;
        const UINT bw = (img.width + 3) / 4, bh = (img.height + 3) / 4;
        img.argb.assign((size_t) img.width * img.height, 0);
        const BYTE* base = &img.blocks[img.levelOffset[0]];
        for (UINT by = 0; by < bh; by++)
            for (UINT bx = 0; bx < bw; bx++)
            {
                DWORD px[16];
                DecodeDxtBlock(base + ((size_t) by * bw + bx) * blockBytes, img.format, px);
                for (UINT y = 0; y < 4; y++)
                    for (UINT x = 0; x < 4; x++)
                    {
                        UINT X = bx * 4 + x, Y = by * 4 + y;
                        if (X < img.width && Y < img.height) img.argb[(size_t) Y * img.width + X] = px[y * 4 + x];
                    }
            }
        img.compressed = false;
        img.format = D3DFMT_A8R8G8B8;
        img.mipLevels = 1;
        img.blocks.clear();
        img.levelOffset.clear();
        img.levelSize.clear();
    }
    void BoxDown(const std::vector<DWORD>& src, UINT sw, UINT sh, std::vector<DWORD>& dst, UINT dw, UINT dh)
    {
        dst.resize((size_t) dw * dh);
        for (UINT y = 0; y < dh; y++)
            for (UINT x = 0; x < dw; x++)
            {
                UINT x0 = x * 2, y0 = y * 2, x1 = x0 + 1 < sw ? x0 + 1 : x0, y1 = y0 + 1 < sh ? y0 + 1 : y0;
                DWORD c[4] = { src[(size_t) y0 * sw + x0], src[(size_t) y0 * sw + x1], src[(size_t) y1 * sw + x0], src[(size_t) y1 * sw + x1] };
                DWORD acc[4] = { 0, 0, 0, 0 };
                for (int k = 0; k < 4; k++) { acc[0] += c[k] >> 24; acc[1] += (c[k] >> 16) & 0xFF; acc[2] += (c[k] >> 8) & 0xFF; acc[3] += c[k] & 0xFF; }
                dst[(size_t) y * dw + x] = ((acc[0] / 4) << 24) | ((acc[1] / 4) << 16) | ((acc[2] / 4) << 8) | (acc[3] / 4);
            }
    }

    void PointSample(const std::vector<DWORD>& src, UINT sw, UINT sh, std::vector<DWORD>& dst, UINT dw, UINT dh)
    {
        dst.resize((size_t) dw * dh);
        const DWORD stepX = (sw << 16) / dw, stepY = (sh << 16) / dh;
        DWORD ay = 0;
        for (UINT y = 0; y < dh; y++, ay += stepY)
        {
            const DWORD* row = &src[(size_t) (ay >> 16) * sw];
            DWORD ax = 0;
            for (UINT x = 0; x < dw; x++, ax += stepX)
                dst[(size_t) y * dw + x] = row[ax >> 16];
        }
    }

    HRESULT CreateFromImage(LPDIRECT3DDEVICE9 pDevice, ShinkouImage& img, UINT Width, UINT Height, UINT MipLevels, DWORD Usage,
                            D3DFORMAT Format, D3DPOOL Pool, DWORD Filter, DWORD MipFilter, D3DCOLOR ColorKey, D3DXIMAGE_INFO* pSrcInfo,
                            LPDIRECT3DTEXTURE9* ppTexture)
    {
        if (Filter == D3DX_DEFAULT) Filter = 0x80004;
        if (MipFilter == D3DX_DEFAULT) MipFilter = 5;
        const bool levelsByFilterTexture = (Filter & 0xFF) == 1 || (MipFilter & 0xFF) == 2 || (MipFilter & 0xFF) == 5;
        if ((Width != 0 && Width != D3DX_DEFAULT && Width != img.width) || (Height != 0 && Height != D3DX_DEFAULT && Height != img.height))
            return E_NOTIMPL;
        if (pSrcInfo)
        {
            pSrcInfo->Width = img.width; pSrcInfo->Height = img.height; pSrcInfo->Depth = 1;
            pSrcInfo->MipLevels = img.mipLevels; pSrcInfo->Format = img.infoFormat != D3DFMT_UNKNOWN ? img.infoFormat : img.format;
            pSrcInfo->ResourceType = D3DRTYPE_TEXTURE; pSrcInfo->ImageFileFormat = img.fileFormat;
        }
        D3DCAPS9 caps;
        if (FAILED(pDevice->GetDeviceCaps(&caps))) return D3DERR_INVALIDCALL;
        UINT tw = img.width, th = img.height, levels = MipLevels;
        ShinkouD3DX::CheckTextureRequirements(caps, &tw, &th, &levels, img.compressed ? img.format : D3DFMT_A8R8G8B8, Pool);
        if (img.compressed && ((tw + 3) / 4 != (img.width + 3) / 4 || (th + 3) / 4 != (img.height + 3) / 4) &&
            (Format == D3DFMT_UNKNOWN || Format == img.format))
            DecompressToArgb(img);
        if (img.compressed && levels > img.mipLevels && (Format == D3DFMT_UNKNOWN || Format == img.format))
            DecompressToArgb(img);

        if (img.compressed)
        {
            if (Format != D3DFMT_UNKNOWN && Format != img.format)
                return E_NOTIMPL;
            LPDIRECT3DTEXTURE9 tex = 0;
            HRESULT hr = pDevice->CreateTexture(tw, th, levels, Usage, img.format, Pool, &tex, NULL);
            if (FAILED(hr)) return hr;
            const UINT blockBytes = img.format == D3DFMT_DXT1 ? 8 : 16;
            UINT avail = levels < img.mipLevels ? levels : img.mipLevels;
            for (UINT i = 0; i < avail; i++)
            {
                D3DLOCKED_RECT lr;
                if (FAILED(tex->LockRect(i, &lr, NULL, 0))) { tex->Release(); return E_FAIL; }
                UINT w = img.width >> i, h = img.height >> i;
                if (!w) w = 1;
                if (!h) h = 1;
                UINT rows = (h + 3) / 4, rowBytes = ((w + 3) / 4) * blockBytes;
                const BYTE* s = &img.blocks[img.levelOffset[i]];
                for (UINT r = 0; r < rows; r++)
                    memcpy((BYTE*) lr.pBits + (size_t) r * lr.Pitch, s + (size_t) r * rowBytes, rowBytes);
                tex->UnlockRect(i);
            }
            *ppTexture = tex;
            return D3D_OK;
        }

        D3DFORMAT fmt = Format == D3DFMT_UNKNOWN ? img.format : Format;
        if (fmt == D3DFMT_R8G8B8) fmt = D3DFMT_X8R8G8B8;
        if (ColorKey && !HasAlpha(fmt)) fmt = D3DFMT_A8R8G8B8;
        if (!BytesPerPixel(fmt)) return E_NOTIMPL;
        if (ColorKey)
            for (size_t i = 0; i < img.argb.size(); i++)
                if (img.argb[i] == ColorKey) img.argb[i] = 0;

        LPDIRECT3DTEXTURE9 tex = 0;
        HRESULT hr = pDevice->CreateTexture(tw, th, levels, Usage, fmt, Pool, &tex, NULL);
        if (FAILED(hr)) return hr;
        const bool sameSize = tw == img.width && th == img.height;
        const bool rawX = sameSize && fmt == D3DFMT_X8R8G8B8 && !ColorKey && !img.xbyte.empty();
        std::vector<DWORD> cur, next;
        if (sameSize) cur = img.argb; else PointSample(img.argb, img.width, img.height, cur, tw, th);
        UINT w = tw, h = th;
        for (UINT i = 0; i < levels; i++)
        {
            if (i > 0)
            {
                UINT nw = w > 1 ? w / 2 : 1, nh = h > 1 ? h / 2 : 1;
                if (levelsByFilterTexture)
                    BoxDown(cur, w, h, next, nw, nh);
                else
                    PointSample(img.argb, img.width, img.height, next, nw, nh);
                cur.swap(next);
                w = nw; h = nh;
            }
            D3DLOCKED_RECT lr;
            if (FAILED(tex->LockRect(i, &lr, NULL, 0))) { tex->Release(); return E_FAIL; }
            const UINT bpp = BytesPerPixel(fmt);
            for (UINT y = 0; y < h; y++)
                for (UINT x = 0; x < w; x++)
                {
                    BYTE* d = (BYTE*) lr.pBits + (size_t) y * lr.Pitch + (size_t) x * bpp;
                    PutPixel(d, fmt, cur[(size_t) y * w + x]);
                    if (rawX && i == 0) d[3] = img.xbyte[(size_t) y * w + x];
                }
            tex->UnlockRect(i);
        }
        *ppTexture = tex;
        return D3D_OK;
    }
}

HRESULT WINAPI D3DXCreateTexture(LPDIRECT3DDEVICE9 pDevice, UINT Width, UINT Height, UINT MipLevels, DWORD Usage,
                                 D3DFORMAT Format, D3DPOOL Pool, LPDIRECT3DTEXTURE9* ppTexture)
{
    if (!pDevice || !ppTexture)
        return D3DERR_INVALIDCALL;
    if (Width == 0 || Width == D3DX_DEFAULT)
        Width = 256;
    if (Height == 0 || Height == D3DX_DEFAULT)
        Height = 256;
    if (MipLevels == D3DX_DEFAULT)
        MipLevels = 0;
    if (Format == D3DFMT_UNKNOWN)
        Format = D3DFMT_A8R8G8B8;
    D3DCAPS9 caps;
    if (FAILED(pDevice->GetDeviceCaps(&caps)))
        return D3DERR_INVALIDCALL;
    ShinkouD3DX::CheckTextureRequirements(caps, &Width, &Height, &MipLevels, Format, Pool);
    return pDevice->CreateTexture(Width, Height, MipLevels, Usage, Format, Pool, ppTexture, NULL);
}

void ShinkouD3DX::CheckTextureRequirements(const D3DCAPS9& caps, UINT* pWidth, UINT* pHeight, UINT* pMipLevels,
                                           D3DFORMAT Format, D3DPOOL Pool)
{
    UINT w = *pWidth, h = *pHeight;
    if (w == D3DX_DEFAULT && h == D3DX_DEFAULT)
        w = h = 256;
    else if (w == D3DX_DEFAULT)
        w = h;
    else if (h == D3DX_DEFAULT)
        h = w;
    if (w == 0) w = 1;
    if (h == 0) h = 1;

    const DWORD tc = caps.TextureCaps;
    if (Pool != D3DPOOL_SCRATCH)
    {
        if (w > caps.MaxTextureWidth) w = caps.MaxTextureWidth;
        if (h > caps.MaxTextureHeight) h = caps.MaxTextureHeight;
        const UINT ratio = (tc & D3DPTEXTURECAPS_SQUAREONLY) ? 1 : (UINT) caps.MaxTextureAspectRatio;
        if (ratio)
        {
            if (w > ratio * h) w = ratio * h;
            if (h > ratio * w) h = ratio * w;
        }
        if (tc & D3DPTEXTURECAPS_POW2)
        {
            UINT p = 1;
            while (p < w) p <<= 1;
            w = p;
            for (p = 1; p < h; p <<= 1) {}
            h = p;
        }
    }
    if (Format == D3DFMT_DXT1 || Format == D3DFMT_DXT2 || Format == D3DFMT_DXT3 || Format == D3DFMT_DXT4 || Format == D3DFMT_DXT5)
    {
        w = (w + 3) & ~3u;
        h = (h + 3) & ~3u;
    }

    UINT levels = *pMipLevels;
    if (Pool != D3DPOOL_SCRATCH &&
        (!(tc & D3DPTEXTURECAPS_MIPMAP) ||
         ((tc & D3DPTEXTURECAPS_NONPOW2CONDITIONAL) && ((w & (w - 1)) || (h & (h - 1))))))
        levels = 1;
    else
    {
        UINT bw = 0, bh = 0;
        for (UINT v = w; v; v >>= 1) bw++;
        for (UINT v = h; v; v >>= 1) bh++;
        const UINT full = bw > bh ? bw : bh;
        if (levels > full || levels == 0)
            levels = full;
    }
    *pWidth = w;
    *pHeight = h;
    *pMipLevels = levels;
}

HRESULT WINAPI D3DXCreateTextureFromFileInMemoryEx(LPDIRECT3DDEVICE9 pDevice, LPCVOID pSrcData, UINT SrcDataSize,
                                                   UINT Width, UINT Height, UINT MipLevels, DWORD Usage, D3DFORMAT Format,
                                                   D3DPOOL Pool, DWORD Filter, DWORD MipFilter, D3DCOLOR ColorKey,
                                                   D3DXIMAGE_INFO* pSrcInfo, PALETTEENTRY* pPalette,
                                                   LPDIRECT3DTEXTURE9* ppTexture)
{
    (void) pPalette;
    if (!pDevice || !pSrcData || !SrcDataSize || !ppTexture)
        return D3DERR_INVALIDCALL;
    ShinkouImage img;
    if (!DecodeImage((const BYTE*) pSrcData, SrcDataSize, img))
        return D3DXERR_INVALIDDATA;
    return CreateFromImage(pDevice, img, Width, Height, MipLevels, Usage, Format, Pool, Filter, MipFilter, ColorKey, pSrcInfo, ppTexture);
}

HRESULT WINAPI D3DXCreateTextureFromFileExA(LPDIRECT3DDEVICE9 pDevice, LPCSTR pSrcFile, UINT Width, UINT Height,
                                            UINT MipLevels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, DWORD Filter,
                                            DWORD MipFilter, D3DCOLOR ColorKey, D3DXIMAGE_INFO* pSrcInfo,
                                            PALETTEENTRY* pPalette, LPDIRECT3DTEXTURE9* ppTexture)
{
    if (!pSrcFile)
        return D3DERR_INVALIDCALL;
    FILE* f = fopen(pSrcFile, "rb");
    if (!f)
        return D3DXERR_INVALIDDATA;
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (len <= 0) { fclose(f); return D3DXERR_INVALIDDATA; }
    std::vector<BYTE> buf((size_t) len);
    size_t got = fread(&buf[0], 1, (size_t) len, f);
    fclose(f);
    if (got != (size_t) len)
        return D3DXERR_INVALIDDATA;
    return D3DXCreateTextureFromFileInMemoryEx(pDevice, &buf[0], (UINT) len, Width, Height, MipLevels, Usage, Format, Pool,
                                               Filter, MipFilter, ColorKey, pSrcInfo, pPalette, ppTexture);
}
