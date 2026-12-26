/* cygnus-2.96 matched TU. */

__attribute__((section(".text.mwl_convBufFmtFromSFD")))
int mwl_convBufFmtFromSFD(unsigned int fmt)
{
    int ret;

    switch (fmt) {
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 3;
        break;
    default:
        ret = 3;
        break;
    }
    return ret;
}
