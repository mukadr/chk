/* options: -std=gnu11 */
/* A member is a declared object too, so __alignof__ takes one of incomplete type, a flexible array member, as GCC does: the kernel's crypto_tfm_ctx_alignment asks the alignment of tfm->__crt_ctx so. */
struct crypto_tfm {
    unsigned flags;
    void *__crt_ctx[] __attribute__((__aligned__(8)));
};
unsigned crypto_tfm_ctx_alignment(void)
{
    struct crypto_tfm *tfm;
    return __alignof__(tfm->__crt_ctx);
}
struct crypto_tfm global;
unsigned dot = __alignof__(global.__crt_ctx);
