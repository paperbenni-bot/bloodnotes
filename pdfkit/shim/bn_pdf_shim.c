// Small C helpers around PDFium that Blood's FFI cannot express directly:
// in-memory FPDF_SaveAsCopy (the PDFium save API takes a callback struct) and a
// Multiply-blend helper for highlighter ink.

#include <fpdfview.h>
#include <fpdf_save.h>
#include <fpdf_edit.h>

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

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

// Saves `doc` to a fresh heap buffer. Returns the total byte length; copies the bytes into
// `out[0..cap]` when `out != NULL && cap >= len`. Freeing is internal; call once with an
// empty buffer to query the length, allocate, then call again to copy. Returns 0 on failure.
unsigned long long bn_pdf_save_into(unsigned long long doc, unsigned char *out, unsigned long long cap) {
    if (doc == 0uLL) return 0uLL;
    BnMemWriter w;
    memset(&w, 0, sizeof(w));
    w.base.version = 1;
    w.base.WriteBlock = bn_write_block;
    w.cap = 65536u;
    w.data = (unsigned char *)malloc(w.cap);
    if (w.data == NULL) return 0uLL;
    if (!FPDF_SaveAsCopy((FPDF_DOCUMENT)(uintptr_t)doc, &w.base, 0 /* FPDF_NO_INCREMENTAL */) || w.failed) {
        free(w.data);
        return 0uLL;
    }
    unsigned long long len = (unsigned long long)w.len;
    if (out != NULL && cap >= len && len > 0uLL) {
        memcpy(out, w.data, (size_t)w.len);
    }
    free(w.data);
    return len;
}

// Highlighter ink should darken like a marker, not cover text; PDF blend mode Multiply.
int bn_pdf_set_multiply(unsigned long long obj) {
    if (obj == 0uLL) return 0;
    FPDFPageObj_SetBlendMode((FPDF_PAGEOBJECT)(uintptr_t)obj, "Multiply");
    return 1;
}
