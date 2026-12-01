/* cygnus-2.96 matched TU. */
#include "godhand/M2vHn.h"

extern int D_0045A560[];

#define REFILL()                                    \
    nxt = *p++;                                     \
    nxt <<= 8;                                      \
    nxt |= (unsigned char)*p++;                     \
    nxt <<= 8;                                      \
    nxt |= (unsigned char)*p++;                     \
    nxt <<= 8;                                      \
    nxt |= (unsigned char)*p++

#define GETBITS(n, dst)                                             \
    if (bitpos >= 32 - (n)) {                                       \
        bitpos -= 32 - (n);                                         \
        if (bitpos != 0) {                                          \
            acc |= nxt >> ((n) - bitpos);                           \
            (dst) = acc >> (32 - (n));                              \
            acc = nxt << bitpos;                                    \
        } else {                                                    \
            (dst) = acc >> (32 - (n));                              \
            acc = nxt;                                              \
        }                                                           \
        REFILL();                                                   \
    } else {                                                        \
        (dst) = acc >> (32 - (n));                                  \
        acc <<= (n);                                                \
        bitpos += (n);                                              \
    }

#define SKIPBITS(n)                                                 \
    bitpos += (n);                                                  \
    if (bitpos >= 32) {                                             \
        bitpos -= 32;                                               \
        acc = nxt << bitpos;                                        \
        REFILL();                                                   \
    } else {                                                        \
        acc <<= (n);                                                \
    }

#define SKIPMATRIX()                                                \
    {                                                               \
        int k;                                                      \
        for (k = 0; k < 64; k++) {                                  \
            SKIPBITS(8);                                            \
        }                                                           \
    }

/* Parse an MPEG-2 extension (sequence, display, quantiser matrix, copyright,
 * scalable, picture display, picture coding, spatial and temporal scalable) into
 * the decoder state at ctx+0x160, counting extensions that arrive after the wrong
 * header and ending the header run. */
__attribute__((section(".text.parseEsc")))
char *parseEsc(char *ctx, char *start)
{
    M2vHandle *hn;
    M2vSeq *d;
    char *p;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    int n;
    int nb;

    /* ctx is the M2V handle; its callers pass it as char *. */
    hn = (M2vHandle *)ctx;
    d = &hn->seq;
    p = (char *)((int)start & ~3);
    bitpos = ((int)start - (int)p) * 8;
    d->escCount = d->escCount + 1;

    acc = *p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    REFILL();

    acc <<= bitpos;
    if (bitpos != 0) {
        d->extStartCode = acc | (nxt >> (32 - bitpos));
        acc = nxt << bitpos;
    } else {
        d->extStartCode = acc;
        acc = nxt;
    }
    REFILL();

    GETBITS(4, d->extId);

    if ((d->expectedCode != 0 && d->expectedCode != 0x10) ||
        (d->expectedExtId != 0 && d->expectedExtId != d->extId)) {
        d->errCount = d->errCount + 1;
    }
    /* The 4 || 7 pair stays grouped: ungrouped, 5 instructions differ. */
    if ((d->lastHeader != 1 &&
         (d->extId == 1 || d->extId == 2 ||
          d->extId == 5)) ||
        (d->lastHeader != 3 &&
         (d->extId == 3 ||
          (d->extId == 4 || d->extId == 7) ||
          d->extId == 8 || d->extId == 9 ||
          d->extId == 10))) {
        d->errCount = d->errCount + 1;
    }

    switch (d->extId) {
    case 1:
        GETBITS(8, d->profileAndLevel);
        GETBITS(1, d->progressiveSequence);
        GETBITS(2, d->chromaFormat);
        GETBITS(2, d->horizontalSizeExt);
        GETBITS(2, d->verticalSizeExt);
        GETBITS(12, d->bitRateExt);
        GETBITS(1, d->markerBit);
        GETBITS(8, d->vbvBufferSizeExt);
        GETBITS(1, d->lowDelay);
        GETBITS(2, d->frameRateExtN);
        GETBITS(5, d->frameRateExtD);
        if (d->chromaFormat != 1) {
            d->chromaFormat = 1;
            d->errCount = d->errCount + 1;
        }
        d->chromaBlocks = D_0045A560[d->chromaFormat];
        calcHvSize((int *)d);
        d->bitRate = (d->bitRateExt << 18) | d->bitRateValue;
        d->vbvBufferSize = (d->vbvBufferSizeExt << 10) | d->vbvBufferSizeValue;
        break;
    case 2:
        GETBITS(3, d->videoFormat);
        GETBITS(1, d->colourDescription);
        if (d->colourDescription != 0) {
            GETBITS(8, d->colourPrimaries);
            GETBITS(8, d->transferCharacteristics);
            GETBITS(8, d->matrixCoefficients);
        }
        GETBITS(14, d->displayHorizontalSize);
        GETBITS(1, d->markerBit);
        GETBITS(14, d->displayVerticalSize);
        break;
    case 3:
        GETBITS(1, d->loadIntraQ);
        if (d->loadIntraQ != 0) {
            SKIPMATRIX();
        }
        GETBITS(1, d->loadNonIntraQ);
        if (d->loadNonIntraQ != 0) {
            SKIPMATRIX();
        }
        GETBITS(1, d->loadChromaIntraQ);
        if (d->loadChromaIntraQ != 0) {
            SKIPMATRIX();
        }
        GETBITS(1, d->loadChromaNonIntraQ);
        if (d->loadChromaNonIntraQ != 0) {
            SKIPMATRIX();
        }
        func_0036E378(d);
        break;
    case 4:
        GETBITS(1, d->copyrightFlag);
        GETBITS(8, d->copyrightIdentifier);
        GETBITS(1, d->originalOrCopy);
        GETBITS(7, d->copyrightReserved);
        GETBITS(1, d->markerBit);
        GETBITS(20, d->copyrightNumber1);
        GETBITS(1, d->markerBit);
        GETBITS(22, d->copyrightNumber2);
        GETBITS(1, d->markerBit);
        GETBITS(22, d->copyrightNumber3);
        break;
    case 5:
        d->hasSeqScalable = 1;
        GETBITS(2, d->scalableMode);
        GETBITS(4, d->layerId);
        if (d->scalableMode == 1) {
            GETBITS(14, d->lowerLayerPredHorizontalSize);
            GETBITS(1, d->markerBit);
            GETBITS(14, d->lowerLayerPredVerticalSize);
            GETBITS(5, d->horizontalSubsamplingM);
            GETBITS(5, d->horizontalSubsamplingN);
            GETBITS(5, d->verticalSubsamplingM);
            GETBITS(5, d->verticalSubsamplingN);
        } else if (d->scalableMode == 3) {
            GETBITS(1, d->pictureMuxEnable);
            if (d->pictureMuxEnable != 0) {
                GETBITS(1, d->muxToProgressiveSequence);
            }
            GETBITS(3, d->pictureMuxOrder);
            GETBITS(3, d->pictureMuxFactor);
        }
        break;
    case 7:
        calcNumberOfFrameCentreOffsets(d);
        for (n = 0; n < d->numFrameCentreOffsets; n++) {
            GETBITS(16, d->frameCentreHorizontalOffset[n]);
            GETBITS(1, d->markerBit);
            GETBITS(16, d->frameCentreVerticalOffset[n]);
            GETBITS(1, d->markerBit);
        }
        break;
    case 8:
        GETBITS(4, d->fCode[0]);
        GETBITS(4, d->fCode[1]);
        GETBITS(4, d->fCode[2]);
        GETBITS(4, d->fCode[3]);
        GETBITS(2, d->intraDcPrecision);
        GETBITS(2, d->pictureStructure);
        GETBITS(1, d->topFieldFirst);
        GETBITS(1, d->framePredFrameDct);
        GETBITS(1, d->concealmentMotionVectors);
        GETBITS(1, d->qScaleType);
        GETBITS(1, d->intraVlcFormat);
        GETBITS(1, d->alternateScan);
        GETBITS(1, d->repeatFirstField);
        GETBITS(1, d->chroma420Type);
        GETBITS(1, d->progressiveFrame);
        GETBITS(1, d->compositeDisplayFlag);
        if (d->compositeDisplayFlag != 0) {
            GETBITS(1, d->vAxis);
            GETBITS(3, d->fieldSequence);
            GETBITS(1, d->subCarrier);
            GETBITS(7, d->burstAmplitude);
            GETBITS(8, d->subCarrierPhase);
        }
        calcHvSize((int *)d);
        calcPictureCodingExt((int *)d);
        if (d->unk3C4 == 0) {
            hn->unk154 = 0;
        }
        break;
    case 9:
        d->hasPicSpatialScalable = 1;
        GETBITS(10, d->lowerLayerTemporalReference);
        GETBITS(1, d->markerBit);
        GETBITS(15, d->lowerLayerHorizontalOffset);
        GETBITS(1, d->markerBit);
        GETBITS(15, d->lowerLayerVerticalOffset);
        GETBITS(2, d->spatialTemporalWeightCodeTableIndex);
        GETBITS(1, d->lowerLayerProgressiveFrame);
        GETBITS(1, d->lowerLayerDeinterlacedFieldSelect);
        break;
    case 10:
        GETBITS(2, d->referenceSelectCode);
        GETBITS(10, d->forwardTemporalReference);
        GETBITS(1, d->markerBit);
        GETBITS(10, d->backwardTemporalReference);
        break;
    default:
        d->errCount = d->errCount + 1;
        break;
    }

    nb = bitpos + (p - start) * 8;
    d->expectedCode = 0;
    d->expectedExtId = 0;
    return start + (nb - 57) / 8;
}
