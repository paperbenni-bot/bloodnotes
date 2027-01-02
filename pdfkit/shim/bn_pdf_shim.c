// Small C helpers around PDFium that Blood's FFI cannot express directly:
// - global PDFium mutex (PDFium APIs are not thread-safe; all calls serialize via g_pdf_mu)
// - in-memory FPDF_SaveAsCopy (the PDFium save API takes a callback struct)
// - Multiply-blend helper for highlighter ink
// - background PDF page render worker so the UI thread never blocks on PDF rasterization.
//
// Worker documents/page handles are owned by the worker thread; the UI thread's export and
// folder-scan calls take the same g_pdf_mu, so only one PDFium call runs at a time.

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include <fpdfview.h>
#include <fpdf_save.h>
#include <fpdf_edit.h>
#include <fpdf_text.h>

#include <math.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    FPDF_FILEWRITE base;
    unsigned char *data;
    size_t len;
    size_t cap;
    int failed;
} BnMemWriter;

static int bn_write_block(FPDF_FILEWRITE *self, const void *data, unsigned long size) {
    BnMemWriter *w = (BnMemWriter *)self;
    if (w == NULL || w->failed) return 0;
    if (data == NULL && size > 0) { w->failed = 1; return 0; }
    if ((size_t)size > SIZE_MAX - w->len) { w->failed = 1; return 0; }
    size_t need = w->len + (size_t)size;
    if (need > w->cap) {
        size_t cap = w->cap != 0 ? w->cap : 65536u;
        while (cap < need) {
            if (cap > SIZE_MAX / 2u) { cap = need; break; }
            cap *= 2u;
        }
        unsigned char *grown = (unsigned char *)realloc(w->data, cap);
        if (grown == NULL) { w->failed = 1; return 0; }
        w->data = grown;
        w->cap = cap;
    }
    if (size > 0) memcpy(w->data + w->len, data, (size_t)size);
    w->len = need;
    return 1;
}

static pthread_mutex_t g_pdf_mu = PTHREAD_MUTEX_INITIALIZER;

// --- mutex-protected PDFium bindings used by Blood --------------------------

void bn_pdf_init(void) {
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_InitLibrary();
    pthread_mutex_unlock(&g_pdf_mu);
}

void bn_pdf_destroy(void) {
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_DestroyLibrary();
    pthread_mutex_unlock(&g_pdf_mu);
}

uint64_t bn_pdf_doc_from_mem(const uint8_t *data, uint64_t len, uint64_t password) {
    if (data == NULL && len > 0u) return 0u;
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_DOCUMENT doc = FPDF_LoadMemDocument((const void *)data, (int)len, (const char *)(uintptr_t)password);
    pthread_mutex_unlock(&g_pdf_mu);
    return (uint64_t)(uintptr_t)doc;
}

int32_t bn_pdf_page_count(uint64_t doc) {
    if (doc == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int32_t n = FPDF_GetPageCount((FPDF_DOCUMENT)(uintptr_t)doc);
    pthread_mutex_unlock(&g_pdf_mu);
    return n;
}

uint64_t bn_pdf_load_page(uint64_t doc, int32_t index) {
    if (doc == 0uLL) return 0uLL;
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_PAGE page = FPDF_LoadPage((FPDF_DOCUMENT)(uintptr_t)doc, index);
    pthread_mutex_unlock(&g_pdf_mu);
    return (uint64_t)(uintptr_t)page;
}

double bn_pdf_page_width(uint64_t page) {
    if (page == 0uLL) return 0.0;
    pthread_mutex_lock(&g_pdf_mu);
    double w = FPDF_GetPageWidth((FPDF_PAGE)(uintptr_t)page);
    pthread_mutex_unlock(&g_pdf_mu);
    return w;
}

double bn_pdf_page_height(uint64_t page) {
    if (page == 0uLL) return 0.0;
    pthread_mutex_lock(&g_pdf_mu);
    double h = FPDF_GetPageHeight((FPDF_PAGE)(uintptr_t)page);
    pthread_mutex_unlock(&g_pdf_mu);
    return h;
}

void bn_pdf_close_page(uint64_t page) {
    if (page == 0uLL) return;
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_ClosePage((FPDF_PAGE)(uintptr_t)page);
    pthread_mutex_unlock(&g_pdf_mu);
}

void bn_pdf_close_doc(uint64_t doc) {
    if (doc == 0uLL) return;
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_CloseDocument((FPDF_DOCUMENT)(uintptr_t)doc);
    pthread_mutex_unlock(&g_pdf_mu);
}

uint64_t bn_pdf_create_path(float x, float y) {
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_PAGEOBJECT obj = FPDFPageObj_CreateNewPath(x, y);
    pthread_mutex_unlock(&g_pdf_mu);
    return (uint64_t)(uintptr_t)obj;
}

int32_t bn_pdf_path_move_to(uint64_t obj, float x, float y) {
    if (obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int r = FPDFPath_MoveTo((FPDF_PAGEOBJECT)(uintptr_t)obj, x, y);
    pthread_mutex_unlock(&g_pdf_mu);
    return r;
}

int32_t bn_pdf_path_line_to(uint64_t obj, float x, float y) {
    if (obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int r = FPDFPath_LineTo((FPDF_PAGEOBJECT)(uintptr_t)obj, x, y);
    pthread_mutex_unlock(&g_pdf_mu);
    return r;
}

int32_t bn_pdf_path_close(uint64_t obj) {
    if (obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int r = FPDFPath_Close((FPDF_PAGEOBJECT)(uintptr_t)obj);
    pthread_mutex_unlock(&g_pdf_mu);
    return r;
}

int32_t bn_pdf_set_draw_mode(uint64_t obj, int32_t fill_mode, int32_t stroke) {
    if (obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int r = FPDFPath_SetDrawMode((FPDF_PAGEOBJECT)(uintptr_t)obj, fill_mode, stroke != 0);
    pthread_mutex_unlock(&g_pdf_mu);
    return r;
}

int32_t bn_pdf_set_stroke_color(uint64_t obj, uint32_t r, uint32_t g, uint32_t b, uint32_t a) {
    if (obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int rr = FPDFPageObj_SetStrokeColor((FPDF_PAGEOBJECT)(uintptr_t)obj, r, g, b, a);
    pthread_mutex_unlock(&g_pdf_mu);
    return rr;
}

int32_t bn_pdf_set_fill_color(uint64_t obj, uint32_t r, uint32_t g, uint32_t b, uint32_t a) {
    if (obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int rr = FPDFPageObj_SetFillColor((FPDF_PAGEOBJECT)(uintptr_t)obj, r, g, b, a);
    pthread_mutex_unlock(&g_pdf_mu);
    return rr;
}

int32_t bn_pdf_set_stroke_width(uint64_t obj, float width) {
    if (obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int r = FPDFPageObj_SetStrokeWidth((FPDF_PAGEOBJECT)(uintptr_t)obj, width);
    pthread_mutex_unlock(&g_pdf_mu);
    return r;
}

int32_t bn_pdf_set_line_cap(uint64_t obj, int32_t cap) {
    if (obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int r = FPDFPageObj_SetLineCap((FPDF_PAGEOBJECT)(uintptr_t)obj, cap);
    pthread_mutex_unlock(&g_pdf_mu);
    return r;
}

int32_t bn_pdf_set_line_join(uint64_t obj, int32_t join) {
    if (obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int r = FPDFPageObj_SetLineJoin((FPDF_PAGEOBJECT)(uintptr_t)obj, join);
    pthread_mutex_unlock(&g_pdf_mu);
    return r;
}

int32_t bn_pdf_insert_object(uint64_t page, uint64_t obj) {
    if (page == 0uLL || obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int r = FPDFPage_InsertObject((FPDF_PAGE)(uintptr_t)page, (FPDF_PAGEOBJECT)(uintptr_t)obj);
    pthread_mutex_unlock(&g_pdf_mu);
    return r;
}

int32_t bn_pdf_generate_content(uint64_t page) {
    if (page == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    int r = FPDFPage_GenerateContent((FPDF_PAGE)(uintptr_t)page);
    pthread_mutex_unlock(&g_pdf_mu);
    return r;
}

// --- text export helpers ---------------------------------------------------

// Extracts one page's text as UTF-8 into `out` (capacity `cap`). Returns total UTF-8 byte
// length needed (0 when the page has no text or on error). When longer than `cap`, nothing is
// written; callers can retry with a larger buffer.
uint64_t bn_pdf_page_text_utf8(uint64_t doc, int32_t index, uint8_t *out, uint64_t cap) {
    if (doc == 0uLL || (out == NULL && cap > 0uLL)) return 0uLL;
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_PAGE page = FPDF_LoadPage((FPDF_DOCUMENT)(uintptr_t)doc, index);
    if (page == NULL) {
        pthread_mutex_unlock(&g_pdf_mu);
        return 0uLL;
    }
    FPDF_TEXTPAGE tp = FPDFText_LoadPage(page);
    if (tp == NULL) {
        FPDF_ClosePage(page);
        pthread_mutex_unlock(&g_pdf_mu);
        return 0uLL;
    }
    int count = FPDFText_CountChars(tp);
    if (count <= 0 || count > 2000000) {
        FPDFText_ClosePage(tp);
        FPDF_ClosePage(page);
        pthread_mutex_unlock(&g_pdf_mu);
        return 0uLL;
    }
    unsigned short *w = (unsigned short *)malloc((size_t)(count + 1) * sizeof(unsigned short));
    if (w == NULL) {
        FPDFText_ClosePage(tp);
        FPDF_ClosePage(page);
        pthread_mutex_unlock(&g_pdf_mu);
        return 0uLL;
    }
    int got = FPDFText_GetText(tp, 0, count, w);
    FPDFText_ClosePage(tp);
    FPDF_ClosePage(page);
    pthread_mutex_unlock(&g_pdf_mu);
    if (got <= 0) {
        free(w);
        return 0uLL;
    }
    size_t units = (size_t)got;
    if (units > (size_t)count + 1u) units = (size_t)count + 1u;
    while (units > 0u && w[units - 1u] == 0u) units--;
    // First pass: compute UTF-8 length.
    size_t need = 0u;
    for (size_t i = 0u; i < units; i++) {
        uint32_t cp = w[i];
        if (cp >= 0xD800u && cp <= 0xDBFFu && i + 1u < units &&
            w[i + 1u] >= 0xDC00u && w[i + 1u] <= 0xDFFFu) {
            cp = 0x10000u + ((cp - 0xD800u) << 10u) + (uint32_t)(w[i + 1u] - 0xDC00u);
            i++;
        } else if (cp >= 0xD800u && cp <= 0xDFFFu) {
            cp = 0x3Fu;
        }
        if (cp == 0u) cp = ' ';
        if (cp < 0x80u) need += 1u;
        else if (cp < 0x800u) need += 2u;
        else if (cp < 0x10000u) need += 3u;
        else need += 4u;
    }
    if (need == 0u) {
        free(w);
        return 0uLL;
    }
    if (need > cap) {
        free(w);
        return (uint64_t)need;
    }
    size_t o = 0u;
    for (size_t i = 0u; i < units; i++) {
        uint32_t cp = w[i];
        if (cp >= 0xD800u && cp <= 0xDBFFu && i + 1u < units &&
            w[i + 1u] >= 0xDC00u && w[i + 1u] <= 0xDFFFu) {
            cp = 0x10000u + ((cp - 0xD800u) << 10u) + (uint32_t)(w[i + 1u] - 0xDC00u);
            i++;
        } else if (cp >= 0xD800u && cp <= 0xDFFFu) {
            cp = 0x3Fu;
        }
        if (cp == 0u) cp = ' ';
        if (cp < 0x80u) {
            out[o++] = (uint8_t)cp;
        } else if (cp < 0x800u) {
            out[o++] = (uint8_t)(0xC0u | (cp >> 6u));
            out[o++] = (uint8_t)(0x80u | (cp & 0x3Fu));
        } else if (cp < 0x10000u) {
            out[o++] = (uint8_t)(0xE0u | (cp >> 12u));
            out[o++] = (uint8_t)(0x80u | ((cp >> 6u) & 0x3Fu));
            out[o++] = (uint8_t)(0x80u | (cp & 0x3Fu));
        } else {
            out[o++] = (uint8_t)(0xF0u | (cp >> 18u));
            out[o++] = (uint8_t)(0x80u | ((cp >> 12u) & 0x3Fu));
            out[o++] = (uint8_t)(0x80u | ((cp >> 6u) & 0x3Fu));
            out[o++] = (uint8_t)(0x80u | (cp & 0x3Fu));
        }
    }
    free(w);
    return (uint64_t)need;
}

uint64_t bn_pdf_load_standard_font(uint64_t doc, const uint8_t *name, uint64_t len) {
    if (doc == 0uLL || name == NULL || len == 0uLL || len > 64uLL) return 0uLL;
    char buf[65];
    memcpy(buf, name, (size_t)len);
    buf[len] = '\0';
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_FONT font = FPDFText_LoadStandardFont((FPDF_DOCUMENT)(uintptr_t)doc, buf);
    pthread_mutex_unlock(&g_pdf_mu);
    return (uint64_t)(uintptr_t)font;
}

void bn_pdf_close_font(uint64_t font) {
    if (font == 0uLL) return;
    pthread_mutex_lock(&g_pdf_mu);
    FPDFFont_Close((FPDF_FONT)(uintptr_t)font);
    pthread_mutex_unlock(&g_pdf_mu);
}

// Decodes UTF-8 into a null-terminated UTF-16LE buffer. Returns UTF-16 code unit count.
static size_t bn_utf8_to_utf16(const uint8_t *src, size_t len, unsigned short *dst, size_t cap) {
    size_t out = 0u;
    size_t i = 0u;
    while (i < len) {
        uint32_t cp = 0x3Fu;
        uint8_t b = src[i];
        if (b < 0x80u) {
            cp = b;
            i += 1u;
        } else if ((b & 0xE0u) == 0xC0u && i + 1u < len) {
            cp = ((uint32_t)(b & 0x1Fu) << 6u) | (uint32_t)(src[i + 1u] & 0x3Fu);
            i += 2u;
        } else if ((b & 0xF0u) == 0xE0u && i + 2u < len) {
            cp = ((uint32_t)(b & 0x0Fu) << 12u) | ((uint32_t)(src[i + 1u] & 0x3Fu) << 6u)
                | (uint32_t)(src[i + 2u] & 0x3Fu);
            i += 3u;
        } else if ((b & 0xF8u) == 0xF0u && i + 3u < len) {
            cp = ((uint32_t)(b & 0x07u) << 18u) | ((uint32_t)(src[i + 1u] & 0x3Fu) << 12u)
                | ((uint32_t)(src[i + 2u] & 0x3Fu) << 6u) | (uint32_t)(src[i + 3u] & 0x3Fu);
            i += 4u;
        } else {
            i += 1u;
        }
        if (cp >= 0xD800u && cp <= 0xDFFFu) cp = 0x3Fu;
        if (cp >= 0x10000u) {
            if (cp > 0x10FFFFu) cp = 0x3Fu;
            if (cp >= 0x10000u) {
                cp -= 0x10000u;
                if (out + 1u < cap) {
                    dst[out++] = (unsigned short)(0xD800u | (cp >> 10u));
                    dst[out++] = (unsigned short)(0xDC00u | (cp & 0x3FFu));
                }
                continue;
            }
        }
        if (out < cap) dst[out++] = (unsigned short)cp;
    }
    if (cap > 0u) dst[out < cap ? out : cap - 1u] = 0u;
    return out;
}

int32_t bn_pdf_add_text_line(
    uint64_t doc, uint64_t page, uint64_t font, const uint8_t *utf8, uint64_t len,
    float a, float b, float c, float d, float e, float f,
    float size, uint32_t r, uint32_t g, uint32_t blue
) {
    if (doc == 0uLL || page == 0uLL || font == 0uLL || (utf8 == NULL && len > 0uLL)) return 0;
    if (len > 65536uLL) len = 65536uLL;
    unsigned short *w = (unsigned short *)malloc((size_t)(len * 2u + 2u) * sizeof(unsigned short));
    if (w == NULL) return 0;
    size_t units = bn_utf8_to_utf16(utf8, (size_t)len, w, (size_t)(len * 2u + 1u));
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_PAGEOBJECT obj = FPDFPageObj_CreateTextObj(
        (FPDF_DOCUMENT)(uintptr_t)doc, (FPDF_FONT)(uintptr_t)font, size);
    int ok = 0;
    if (obj != NULL && units > 0u) {
        if (FPDFText_SetText(obj, (FPDF_WIDESTRING)w)) {
            (void)FPDFPageObj_SetFillColor(obj, r, g, blue, 255u);
            (void)FPDFPageObj_Transform(obj, a, b, c, d, e, f);
            ok = FPDFPage_InsertObject((FPDF_PAGE)(uintptr_t)page, obj) ? 1 : 0;
        }
        if (!ok) {
            // PDFium owns the object only after insertion; release a failed one via page cleanup
            // is not available here, so it is left for document teardown.
        }
    }
    pthread_mutex_unlock(&g_pdf_mu);
    free(w);
    return ok;
}

uint64_t bn_pdf_page_new(uint64_t doc, int32_t index, float width, float height) {
    if (doc == 0uLL) return 0uLL;
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_PAGE page = FPDFPage_New((FPDF_DOCUMENT)(uintptr_t)doc, index, width, height);
    pthread_mutex_unlock(&g_pdf_mu);
    return (uint64_t)(uintptr_t)page;
}

// Saves `doc` to a fresh heap buffer. Returns the total byte length; copies the bytes into
// `out[0..cap]` when `out != NULL && cap >= len`. Call once with an empty buffer to query
// the length, allocate, then call again to copy. Returns 0 on failure.
uint64_t bn_pdf_save_into(uint64_t doc, uint8_t *out, uint64_t cap) {
    if (doc == 0uLL) return 0uLL;
    BnMemWriter w;
    memset(&w, 0, sizeof(w));
    w.base.version = 1;
    w.base.WriteBlock = bn_write_block;
    w.cap = 65536u;
    w.data = (unsigned char *)malloc(w.cap);
    if (w.data == NULL) return 0uLL;
    pthread_mutex_lock(&g_pdf_mu);
    int ok = FPDF_SaveAsCopy((FPDF_DOCUMENT)(uintptr_t)doc, &w.base, 0 /* FPDF_NO_INCREMENTAL */);
    pthread_mutex_unlock(&g_pdf_mu);
    if (!ok || w.failed) {
        free(w.data);
        return 0uLL;
    }
    uint64_t len = (uint64_t)w.len;
    if (out != NULL && cap >= len && len > 0uLL) {
        memcpy(out, w.data, (size_t)w.len);
    }
    free(w.data);
    return len;
}

// Highlighter ink should darken like a marker, not cover text; PDF blend mode Multiply.
int32_t bn_pdf_set_multiply(uint64_t obj) {
    if (obj == 0uLL) return 0;
    pthread_mutex_lock(&g_pdf_mu);
    FPDFPageObj_SetBlendMode((FPDF_PAGEOBJECT)(uintptr_t)obj, "Multiply");
    pthread_mutex_unlock(&g_pdf_mu);
    return 1;
}

// --- background render worker -------------------------------------------------

#define BN_PDF_MAX_SLOTS 32u
#define BN_PDF_QUEUE 64u
#define BN_PDF_STATUS_PENDING 0
#define BN_PDF_STATUS_READY 1
#define BN_PDF_STATUS_FAILED 2
#define BN_PDF_STATUS_RUNNING (-1)

typedef struct {
    uint64_t id;
    uint64_t doc_gen;
    uint32_t page_ix;
    uint32_t out_w;
    uint32_t out_h;
    float gx;
    float gy;
    float gscale;
    float dpr;
    float page_w;
    float page_h;
} BnPdfJob;

typedef struct {
    uint64_t id;
    int32_t status;
    BnPdfJob job;
    uint8_t *pixels;
    uint64_t len;
} BnPdfSlot;

typedef struct {
    pthread_mutex_t mu;
    pthread_cond_t cv;
    int started;
    int stop;
    pthread_t thread;
    uint8_t *doc_bytes;
    uint64_t doc_len;
    uint64_t doc_gen;
    BnPdfSlot slots[BN_PDF_MAX_SLOTS];
    uint64_t queue[BN_PDF_QUEUE];
    uint32_t q_head;
    uint32_t q_tail;
    uint64_t next_id;
} BnPdfWorker;

static BnPdfWorker g_w = {
    .mu = PTHREAD_MUTEX_INITIALIZER,
    .cv = PTHREAD_COND_INITIALIZER,
};

// Worker-thread-owned PDFium state (only touched while holding g_pdf_mu, except loaded_gen
// which only the worker reads/writes).
static FPDF_DOCUMENT g_loaded_doc = NULL;
static FPDF_PAGE g_loaded_page = NULL;
static uint32_t g_loaded_page_ix = 0u;
static uint8_t *g_loaded_bytes = NULL;
static uint64_t g_loaded_len = 0u;
static uint64_t g_loaded_gen = 0u;

static void bn_worker_close_doc_locked(void) {
    if (g_loaded_page != NULL) {
        FPDF_ClosePage(g_loaded_page);
        g_loaded_page = NULL;
    }
    if (g_loaded_doc != NULL) {
        FPDF_CloseDocument(g_loaded_doc);
        g_loaded_doc = NULL;
    }
    free(g_loaded_bytes);
    g_loaded_bytes = NULL;
    g_loaded_len = 0u;
    g_loaded_gen = 0u;
}

// Renders `page` into RGBA bytes, matching the camera mapping used by Bloodnotes:
// page logical points -> viewport logical points via gx/gy/gscale, then physical pixels via dpr.
// The sheet rect is composited over white; outside stays transparent. Caller holds g_pdf_mu.
static int bn_render_page_rgba(
    FPDF_PAGE page,
    uint8_t *out,
    uint32_t out_w,
    uint32_t out_h,
    float gx,
    float gy,
    float gscale,
    float dpr,
    float page_w,
    float page_h
) {
    if (page == NULL || out == NULL || out_w == 0u || out_h == 0u) return 0;
    if (!(gscale > 0.0f) || !(dpr > 0.0f) || !(page_w > 0.0f) || !(page_h > 0.0f)) return 0;
    if (!isfinite(gscale) || !isfinite(dpr) || !isfinite(gx) || !isfinite(gy) ||
        !isfinite(page_w) || !isfinite(page_h)) return 0;
    double pw = FPDF_GetPageWidth(page);
    double ph = FPDF_GetPageHeight(page);
    if (!(pw > 0.0) || !(ph > 0.0)) return 0;
    int w = (int)out_w;
    int h = (int)out_h;
    FPDF_BITMAP bmp = FPDFBitmap_CreateEx(w, h, FPDFBitmap_BGRA, out, w * 4);
    if (bmp == NULL) return 0;
    FPDFBitmap_FillRect(bmp, 0, 0, w, h, 0x00000000u);
    float sx = (page_w / (float)pw) * gscale * dpr;
    float sy = (page_h / (float)ph) * gscale * dpr;
    FS_MATRIX mat = { sx, 0.0f, 0.0f, sy, gx * dpr, gy * dpr };
    FS_RECTF clip = { 0.0f, 0.0f, (float)out_w, (float)out_h };
    FPDF_RenderPageBitmapWithMatrix(bmp, page, &mat, &clip, 0);
    FPDFBitmap_Destroy(bmp);
    float px0 = gx * dpr;
    float py0 = gy * dpr;
    float px1 = (gx + page_w * gscale) * dpr;
    float py1 = (gy + page_h * gscale) * dpr;
    for (uint32_t y = 0u; y < out_h; y++) {
        float yf = (float)y;
        int inside_y = (yf >= py0 && yf < py1);
        size_t row = (size_t)y * (size_t)out_w * 4u;
        for (uint32_t x = 0u; x < out_w; x++) {
            size_t o = row + (size_t)x * 4u;
            float xf = (float)x;
            if (inside_y && xf >= px0 && xf < px1) {
                float b = (float)out[o];
                float g = (float)out[o + 1u];
                float r = (float)out[o + 2u];
                float a = (float)out[o + 3u];
                float af = a / 255.0f;
                float inv = 1.0f - af;
                float rr = r * af + 255.0f * inv;
                float gg = g * af + 255.0f * inv;
                float bb = b * af + 255.0f * inv;
                if (rr < 0.0f) rr = 0.0f; else if (rr > 255.0f) rr = 255.0f;
                if (gg < 0.0f) gg = 0.0f; else if (gg > 255.0f) gg = 255.0f;
                if (bb < 0.0f) bb = 0.0f; else if (bb > 255.0f) bb = 255.0f;
                out[o] = (uint8_t)(rr + 0.5f);
                out[o + 1u] = (uint8_t)(gg + 0.5f);
                out[o + 2u] = (uint8_t)(bb + 0.5f);
                out[o + 3u] = 255u;
            } else {
                out[o] = 0u;
                out[o + 1u] = 0u;
                out[o + 2u] = 0u;
                out[o + 3u] = 0u;
            }
        }
    }
    return 1;
}

// Synchronous full-page thumbnail render used for home/library thumbnails on cache misses.
// Caller allocates `out_w * out_h * 4` bytes and passes the exact capacity; pixels are RGBA8
// over white (full page, no transparent margins). Serialized by the same global PDFium mutex.
uint64_t bn_pdf_render_page_rgba(
    const uint8_t *data,
    uint64_t len,
    int32_t page_ix,
    uint32_t out_w,
    uint32_t out_h,
    uint8_t *out,
    uint64_t cap
) {
    if (data == NULL || len == 0u || out == NULL || out_w == 0u || out_h == 0u) return 0uLL;
    uint64_t need = (uint64_t)out_w * (uint64_t)out_h * 4uLL;
    if (cap < need || need > 64uLL * 1024uLL * 1024uLL) return 0uLL;
    pthread_mutex_lock(&g_pdf_mu);
    FPDF_DOCUMENT doc = FPDF_LoadMemDocument((const void *)data, (int)len, NULL);
    if (doc == NULL) {
        pthread_mutex_unlock(&g_pdf_mu);
        return 0uLL;
    }
    FPDF_PAGE page = FPDF_LoadPage(doc, page_ix);
    uint64_t got = 0uLL;
    if (page != NULL) {
        double pw = FPDF_GetPageWidth(page);
        double ph = FPDF_GetPageHeight(page);
        if (pw > 0.0 && ph > 0.0) {
            // Letterbox/fit the PDF page into the requested thumbnail bounds (aspect is
            // normally exact, but clamp to the smaller scale if rounding differs).
            float sx = (float)out_w / (float)pw;
            float sy = (float)out_h / (float)ph;
            float sc = sx < sy ? sx : sy;
            int ok = bn_render_page_rgba(
                page, out, out_w, out_h, 0.0f, 0.0f, sc, 1.0f,
                (float)pw, (float)ph
            );
            if (ok) got = need;
        }
        FPDF_ClosePage(page);
    }
    FPDF_CloseDocument(doc);
    pthread_mutex_unlock(&g_pdf_mu);
    return got;
}

static BnPdfSlot *bn_find_slot_locked(uint64_t id) {
    if (id == 0uLL) return NULL;
    for (uint32_t i = 0u; i < BN_PDF_MAX_SLOTS; i++) {
        if (g_w.slots[i].id == id) return &g_w.slots[i];
    }
    return NULL;
}

static void *bn_worker_main(void *arg) {
    (void)arg;
    uint8_t *copy = NULL;
    for (;;) {
        pthread_mutex_lock(&g_w.mu);
        while (!g_w.stop && g_w.q_head == g_w.q_tail) {
            pthread_cond_wait(&g_w.cv, &g_w.mu);
        }
        if (g_w.stop) {
            pthread_mutex_unlock(&g_w.mu);
            break;
        }
        uint64_t id = g_w.queue[g_w.q_head];
        g_w.q_head = (g_w.q_head + 1u) % BN_PDF_QUEUE;
        BnPdfSlot *slot = bn_find_slot_locked(id);
        if (slot == NULL || slot->status != BN_PDF_STATUS_PENDING) {
            pthread_mutex_unlock(&g_w.mu);
            continue;
        }
        BnPdfJob job = slot->job;
        uint64_t cur_gen = g_w.doc_gen;
        if (job.doc_gen != cur_gen) {
            slot->status = BN_PDF_STATUS_FAILED;
            pthread_cond_broadcast(&g_w.cv);
            pthread_mutex_unlock(&g_w.mu);
            continue;
        }
        slot->status = BN_PDF_STATUS_RUNNING;
        uint64_t copy_len = 0u;
        if (job.doc_gen != g_loaded_gen || g_loaded_doc == NULL) {
            copy_len = g_w.doc_len;
            if (copy_len > 0u && g_w.doc_bytes != NULL) {
                copy = (uint8_t *)malloc((size_t)copy_len);
                if (copy != NULL) memcpy(copy, g_w.doc_bytes, (size_t)copy_len);
            }
        }
        pthread_mutex_unlock(&g_w.mu);

        uint8_t *pixels = NULL;
        uint64_t len = 0u;
        int ok = 0;
        pthread_mutex_lock(&g_pdf_mu);
        if (copy != NULL) {
            bn_worker_close_doc_locked();
            g_loaded_bytes = copy;
            g_loaded_len = copy_len;
            copy = NULL;
            g_loaded_doc = FPDF_LoadMemDocument(g_loaded_bytes, (int)g_loaded_len, NULL);
            if (g_loaded_doc != NULL) g_loaded_gen = job.doc_gen;
        }
        if (g_loaded_doc != NULL && g_loaded_gen == job.doc_gen) {
            if (g_loaded_page == NULL || g_loaded_page_ix != job.page_ix) {
                if (g_loaded_page != NULL) {
                    FPDF_ClosePage(g_loaded_page);
                    g_loaded_page = NULL;
                }
                g_loaded_page = FPDF_LoadPage(g_loaded_doc, (int)job.page_ix);
                if (g_loaded_page != NULL) g_loaded_page_ix = job.page_ix;
            }
            if (g_loaded_page != NULL) {
                size_t bytes = (size_t)job.out_w * (size_t)job.out_h * 4u;
                pixels = (uint8_t *)malloc(bytes);
                if (pixels != NULL) {
                    ok = bn_render_page_rgba(
                        g_loaded_page, pixels, job.out_w, job.out_h,
                        job.gx, job.gy, job.gscale, job.dpr, job.page_w, job.page_h);
                    if (ok) len = (uint64_t)bytes;
                }
            }
        }
        pthread_mutex_unlock(&g_pdf_mu);
        free(copy);
        copy = NULL;

        pthread_mutex_lock(&g_w.mu);
        BnPdfSlot *s2 = bn_find_slot_locked(job.id);
        if (s2 != NULL && s2->status == BN_PDF_STATUS_RUNNING) {
            if (ok && pixels != NULL) {
                s2->pixels = pixels;
                s2->len = len;
                s2->status = BN_PDF_STATUS_READY;
            } else {
                free(pixels);
                s2->status = BN_PDF_STATUS_FAILED;
            }
            pthread_cond_broadcast(&g_w.cv);
        } else {
            free(pixels);
        }
        pthread_mutex_unlock(&g_w.mu);
    }
    pthread_mutex_lock(&g_pdf_mu);
    bn_worker_close_doc_locked();
    pthread_mutex_unlock(&g_pdf_mu);
    return NULL;
}

static int bn_worker_ensure_started_locked(void) {
    if (g_w.started) return 1;
    g_w.stop = 0;
    if (pthread_create(&g_w.thread, NULL, bn_worker_main, NULL) != 0) return 0;
    g_w.started = 1;
    return 1;
}

uint64_t bn_pdf_worker_set_doc(const uint8_t *data, uint64_t len) {
    if (data == NULL || len == 0u) return 0uLL;
    uint8_t *copy = (uint8_t *)malloc((size_t)len);
    if (copy == NULL) return 0uLL;
    memcpy(copy, data, (size_t)len);
    pthread_mutex_lock(&g_w.mu);
    free(g_w.doc_bytes);
    g_w.doc_bytes = copy;
    g_w.doc_len = len;
    g_w.doc_gen += 1u;
    if (g_w.doc_gen == 0uLL) g_w.doc_gen = 1uLL;
    if (!bn_worker_ensure_started_locked()) {
        pthread_mutex_unlock(&g_w.mu);
        return 0uLL;
    }
    // Cancel all previous jobs; their queued ids will be skipped by the worker.
    for (uint32_t i = 0u; i < BN_PDF_MAX_SLOTS; i++) {
        free(g_w.slots[i].pixels);
        g_w.slots[i].pixels = NULL;
        g_w.slots[i].len = 0u;
        g_w.slots[i].id = 0uLL;
        g_w.slots[i].status = BN_PDF_STATUS_FAILED;
    }
    g_w.q_head = 0u;
    g_w.q_tail = 0u;
    uint64_t gen = g_w.doc_gen;
    pthread_cond_broadcast(&g_w.cv);
    pthread_mutex_unlock(&g_w.mu);
    return gen;
}

uint64_t bn_pdf_worker_submit(
    uint64_t doc_gen,
    uint32_t page_ix,
    uint32_t out_w,
    uint32_t out_h,
    float gx,
    float gy,
    float gscale,
    float dpr,
    float page_w,
    float page_h
) {
    if (doc_gen == 0uLL || out_w == 0u || out_h == 0u) return 0uLL;
    pthread_mutex_lock(&g_w.mu);
    if (!bn_worker_ensure_started_locked()) {
        pthread_mutex_unlock(&g_w.mu);
        return 0uLL;
    }
    if (doc_gen != g_w.doc_gen) {
        pthread_mutex_unlock(&g_w.mu);
        return 0uLL;
    }
    uint32_t queue_len = (g_w.q_tail + BN_PDF_QUEUE - g_w.q_head) % BN_PDF_QUEUE;
    if (queue_len >= BN_PDF_QUEUE - 1u) {
        pthread_mutex_unlock(&g_w.mu);
        return 0uLL;
    }
    uint32_t slot_ix = BN_PDF_MAX_SLOTS;
    for (uint32_t i = 0u; i < BN_PDF_MAX_SLOTS; i++) {
        if (g_w.slots[i].id == 0uLL) { slot_ix = i; break; }
    }
    if (slot_ix == BN_PDF_MAX_SLOTS) {
        pthread_mutex_unlock(&g_w.mu);
        return 0uLL;
    }
    g_w.next_id += 1u;
    if (g_w.next_id == 0uLL) g_w.next_id = 1uLL;
    uint64_t id = g_w.next_id;
    BnPdfSlot *slot = &g_w.slots[slot_ix];
    slot->id = id;
    slot->status = BN_PDF_STATUS_PENDING;
    slot->pixels = NULL;
    slot->len = 0u;
    slot->job = (BnPdfJob){
        .id = id,
        .doc_gen = doc_gen,
        .page_ix = page_ix,
        .out_w = out_w,
        .out_h = out_h,
        .gx = gx,
        .gy = gy,
        .gscale = gscale,
        .dpr = dpr,
        .page_w = page_w,
        .page_h = page_h,
    };
    g_w.queue[g_w.q_tail] = id;
    g_w.q_tail = (g_w.q_tail + 1u) % BN_PDF_QUEUE;
    pthread_cond_broadcast(&g_w.cv);
    pthread_mutex_unlock(&g_w.mu);
    return id;
}

int32_t bn_pdf_worker_status(uint64_t id) {
    pthread_mutex_lock(&g_w.mu);
    BnPdfSlot *slot = bn_find_slot_locked(id);
    int32_t status = slot != NULL ? slot->status : BN_PDF_STATUS_FAILED;
    if (status == BN_PDF_STATUS_RUNNING) status = BN_PDF_STATUS_PENDING;
    pthread_mutex_unlock(&g_w.mu);
    return status;
}

// Two-call result copy: with `out == NULL`/empty returns the byte length; with enough
// capacity copies the RGBA bytes and releases the slot. Returns the byte length (0 on error).
uint64_t bn_pdf_worker_take(uint64_t id, uint8_t *out, uint64_t cap) {
    pthread_mutex_lock(&g_w.mu);
    BnPdfSlot *slot = bn_find_slot_locked(id);
    if (slot == NULL || slot->status != BN_PDF_STATUS_READY) {
        pthread_mutex_unlock(&g_w.mu);
        return 0uLL;
    }
    uint64_t len = slot->len;
    if (out == NULL || cap < len) {
        pthread_mutex_unlock(&g_w.mu);
        return len;
    }
    if (len > 0uLL) memcpy(out, slot->pixels, (size_t)len);
    free(slot->pixels);
    slot->pixels = NULL;
    slot->len = 0u;
    slot->id = 0uLL;
    slot->status = BN_PDF_STATUS_FAILED;
    pthread_mutex_unlock(&g_w.mu);
    return len;
}

void bn_pdf_worker_release(uint64_t id) {
    if (id == 0uLL) return;
    pthread_mutex_lock(&g_w.mu);
    BnPdfSlot *slot = bn_find_slot_locked(id);
    if (slot != NULL) {
        free(slot->pixels);
        slot->pixels = NULL;
        slot->len = 0u;
        slot->id = 0uLL;
        slot->status = BN_PDF_STATUS_FAILED;
        pthread_cond_broadcast(&g_w.cv);
    }
    pthread_mutex_unlock(&g_w.mu);
}

void bn_pdf_worker_wait(uint32_t timeout_ms) {
    pthread_mutex_lock(&g_w.mu);
    if (!g_w.started) {
        pthread_mutex_unlock(&g_w.mu);
        return;
    }
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    uint64_t nsec = (uint64_t)ts.tv_nsec + (uint64_t)timeout_ms * 1000000ULL;
    ts.tv_sec += (time_t)(nsec / 1000000000ULL);
    ts.tv_nsec = (long)(nsec % 1000000000ULL);
    (void)pthread_cond_timedwait(&g_w.cv, &g_w.mu, &ts);
    pthread_mutex_unlock(&g_w.mu);
}

void bn_pdf_worker_shutdown(void) {
    pthread_mutex_lock(&g_w.mu);
    int started = g_w.started;
    if (started) {
        g_w.stop = 1;
        pthread_cond_broadcast(&g_w.cv);
    }
    pthread_mutex_unlock(&g_w.mu);
    if (started) {
        pthread_join(g_w.thread, NULL);
        pthread_mutex_lock(&g_w.mu);
        g_w.started = 0;
        g_w.stop = 0;
        free(g_w.doc_bytes);
        g_w.doc_bytes = NULL;
        g_w.doc_len = 0u;
        g_w.doc_gen += 1u;
        for (uint32_t i = 0u; i < BN_PDF_MAX_SLOTS; i++) {
            free(g_w.slots[i].pixels);
            g_w.slots[i].pixels = NULL;
            g_w.slots[i].len = 0u;
            g_w.slots[i].id = 0uLL;
            g_w.slots[i].status = BN_PDF_STATUS_FAILED;
        }
        g_w.q_head = 0u;
        g_w.q_tail = 0u;
        pthread_mutex_unlock(&g_w.mu);
    }
}
