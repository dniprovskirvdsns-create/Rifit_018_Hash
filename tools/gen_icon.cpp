#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {

#pragma pack(push, 1)
struct IcoHeader {
    uint16_t reserved;
    uint16_t type;
    uint16_t count;
};

struct IcoDirEntry {
    uint8_t width;
    uint8_t height;
    uint8_t color_count;
    uint8_t reserved;
    uint16_t planes;
    uint16_t bit_count;
    uint32_t bytes_in_res;
    uint32_t image_offset;
};

struct BitmapInfoHeader {
    uint32_t biSize;
    int32_t  biWidth;
    int32_t  biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t  biXPelsPerMeter;
    int32_t  biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
};
#pragma pack(pop)

struct RGBA {
    uint8_t r, g, b, a;
};

void fill_rect(std::vector<RGBA>& img, int w, int h, int x0, int y0, int rw, int rh, RGBA c) {
    for (int y = y0; y < y0 + rh; ++y) {
        for (int x = x0; x < x0 + rw; ++x) {
            if (x >= 0 && x < w && y >= 0 && y < h) {
                img[static_cast<size_t>(y * w + x)] = c;
            }
        }
    }
}

void draw_r_glyph(std::vector<RGBA>& img, int w, int h, int ox, int oy, int scale, RGBA fg) {
    static const char* glyph[7] = {
        "11110",
        "10001",
        "10001",
        "11110",
        "10100",
        "10010",
        "10001"
    };
    for (int gy = 0; gy < 7; ++gy) {
        for (int gx = 0; gx < 5; ++gx) {
            if (glyph[gy][gx] == '1') {
                fill_rect(img, w, h, ox + gx * scale, oy + gy * scale, scale, scale, fg);
            }
        }
    }
}

std::vector<uint8_t> build_dib_32(int size, RGBA bg, RGBA border, RGBA fg) {
    std::vector<RGBA> img(static_cast<size_t>(size * size), bg);

    int b = (size >= 32) ? 2 : 1;
    fill_rect(img, size, size, 0, 0, size, b, border);
    fill_rect(img, size, size, 0, size - b, size, b, border);
    fill_rect(img, size, size, 0, 0, b, size, border);
    fill_rect(img, size, size, size - b, 0, b, size, border);

    int scale = (size >= 32) ? 3 : 2;
    int gw = 5 * scale;
    int gh = 7 * scale;
    int ox = (size - gw) / 2;
    int oy = (size - gh) / 2;
    draw_r_glyph(img, size, size, ox, oy, scale, fg);

    BitmapInfoHeader bih{};
    bih.biSize = sizeof(BitmapInfoHeader);
    bih.biWidth = size;
    bih.biHeight = size * 2;
    bih.biPlanes = 1;
    bih.biBitCount = 32;
    bih.biCompression = 0;

    size_t xor_bytes = static_cast<size_t>(size * size * 4);
    size_t mask_stride = static_cast<size_t>(((size + 31) / 32) * 4);
    size_t mask_bytes = mask_stride * static_cast<size_t>(size);
    bih.biSizeImage = static_cast<uint32_t>(xor_bytes + mask_bytes);

    std::vector<uint8_t> blob(sizeof(BitmapInfoHeader) + xor_bytes + mask_bytes, 0);
    std::memcpy(blob.data(), &bih, sizeof(BitmapInfoHeader));

    uint8_t* xor_ptr = blob.data() + sizeof(BitmapInfoHeader);
    for (int y = 0; y < size; ++y) {
        int src_y = size - 1 - y;
        for (int x = 0; x < size; ++x) {
            RGBA c = img[static_cast<size_t>(src_y * size + x)];
            size_t idx = static_cast<size_t>(y * size + x) * 4;
            xor_ptr[idx + 0] = c.b;
            xor_ptr[idx + 1] = c.g;
            xor_ptr[idx + 2] = c.r;
            xor_ptr[idx + 3] = c.a;
        }
    }
    return blob;
}

} // namespace

int main(int argc, char* argv[]) {
    std::string out_path = (argc > 1) ? argv[1] : "res/icons/rifit.ico";

    RGBA bg     {22, 26, 34, 255};
    RGBA border {58, 134, 255, 255};
    RGBA fg     {240, 244, 250, 255};

    std::vector<int> sizes = {16, 32};
    std::vector<std::vector<uint8_t>> images;
    images.reserve(sizes.size());
    for (int s : sizes) {
        images.push_back(build_dib_32(s, bg, border, fg));
    }

    IcoHeader hdr{};
    hdr.reserved = 0;
    hdr.type = 1;
    hdr.count = static_cast<uint16_t>(sizes.size());

    uint32_t offset = static_cast<uint32_t>(sizeof(IcoHeader) + sizeof(IcoDirEntry) * sizes.size());
    std::vector<IcoDirEntry> entries(sizes.size());
    for (size_t i = 0; i < sizes.size(); ++i) {
        int s = sizes[i];
        entries[i].width = static_cast<uint8_t>(s);
        entries[i].height = static_cast<uint8_t>(s);
        entries[i].color_count = 0;
        entries[i].reserved = 0;
        entries[i].planes = 1;
        entries[i].bit_count = 32;
        entries[i].bytes_in_res = static_cast<uint32_t>(images[i].size());
        entries[i].image_offset = offset;
        offset += entries[i].bytes_in_res;
    }

    std::ofstream ofs(out_path, std::ios::binary);
    if (!ofs) {
        std::cerr << "Failed to open icon output: " << out_path << "\n";
        return 1;
    }
    ofs.write(reinterpret_cast<const char*>(&hdr), sizeof(hdr));
    ofs.write(reinterpret_cast<const char*>(entries.data()), static_cast<std::streamsize>(sizeof(IcoDirEntry) * entries.size()));
    for (const auto& img : images) {
        ofs.write(reinterpret_cast<const char*>(img.data()), static_cast<std::streamsize>(img.size()));
    }
    return 0;
}
