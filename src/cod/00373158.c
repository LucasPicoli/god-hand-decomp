/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/heapArena.h"
#include "godhand/newlibStdlib.h"
#include "godhand/seqNode.h"

/* The functions here take void *: BGM nodes (cSndBgmNode) and voices (SndVoiceNode) both start with
 * SndVoiceNode's fields. */
extern void func_003745C0(void *, int, float, int);
extern void func_00373FF0(void *, int, float);

__attribute__((section(".text.SetSequenceEntry_373158")))
int SetSequenceEntry_373158(void *a0, int a1) {
    SndVoiceNode *n = a0;
    SndSeBankEnt *ent;
    int s1;
    int ret;
    int b;
    int reset;

    ent = n->entTbl + a1;
    n->ent = ent;
    n->count = ent->trackNum;
    b = ent->unk0B;
    n->entry = a1;
    n->mode = b & 3;
    memcpy(n->unk5C, ent->unk11, sizeof(n->unk5C));

    if (n->ent->unk10 == 0) {
        s1 = 0;
    } else {
        s1 = n->unk7C;
    }
    ret = func_00373B20(n);
    if (ret == 1) {
        s1 = func_00374360(n, n->unk74, n->ent);
    } else {
        if ((unsigned int)((n->ent->unk0B >> 2) & 3) < 2 && (n->flags & SNDSEQ_F_KEEP)) {
            reset = 1;
        } else {
            reset = 0;
            n->flags = n->flags & ~SNDSEQ_F_KEEP;
        }
        s1 = func_00373D90(n, n->unk74, n->ent, s1, reset);
    }
    n->flags |= SNDSEQ_F_SET;
    if (s1 == 0) {
        ResetNodeData_3733C8(n);
    }
    return s1;
}

__attribute__((section(".text.UpdateSequenceEntry_373298")))
int UpdateSequenceEntry_373298(void *a0, int a1) {
    SndVoiceNode *n = a0;
    SndSeBankEnt *ent;
    int s1;
    int ret;
    int b;
    int reset;
    int t;

    ent = n->entTbl + a1;
    n->ent = ent;
    n->count = ent->trackNum;
    b = ent->unk0B;
    n->entry = a1;
    n->mode = b & 3;
    memcpy(n->unk5C, ent->unk11, sizeof(n->unk5C));

    if (n->ent->unk10 == 0) {
        s1 = 0;
    } else {
        s1 = n->unk7C;
    }
    ret = func_00373B20(n);
    if (ret == 1) {
        s1 = func_00374508(n, n->unk74, n->ent);
    } else {
        t = n->flags;
        if ((unsigned int)((n->ent->unk0B >> 2) & 3) < 2 && (t & SNDSEQ_F_KEEP)) {
            reset = 1;
        } else {
            reset = 0;
            n->flags = t & ~SNDSEQ_F_KEEP;
        }
        s1 = func_00373F38(n, n->unk74, n->ent, s1, reset);
    }
    if (s1 == 0) {
        ResetNodeData_3733C8(n);
    }
    return s1;
}

__attribute__((section(".text.UpdateSequenceNode_373430")))
void UpdateSequenceNode_373430(void *a0) {
    if (func_00373A50(a0) != 0) {
        if (func_00373B20(a0) == 1) {
            func_00374548(a0);
        } else {
            func_00373F78(a0);
        }
    }
}

__attribute__((section(".text.UpdateSequenceNodeSetFlag_373488")))
void UpdateSequenceNodeSetFlag_373488(void *a0) {
    SndVoiceNode *n = a0;
    if (func_00373A50(a0) != 0) {
        if (func_00373B20(a0) == 1) {
            func_00374570(a0);
        } else {
            func_00373FA0(a0);
        }
        n->flags |= SNDSEQ_F_SET;
    }
}

__attribute__((section(".text.UpdateSequenceNodeWeighted_373560")))
void UpdateSequenceNodeWeighted_373560(void *a0, int a1, float f) {
    SndVoiceNode *n = a0;
    if (func_00373A50(a0) != 0) {
        if (func_00373B20(a0) == 1) {
            func_003745C0(a0, n->mode, f, a1);
        } else {
            func_00373FF0(a0, n->mode, f);
        }
    }
}

__attribute__((section(".text.ForwardSequenceItems_373690")))
void ForwardSequenceItems_373690(void *a0, int a1, int a2) {
    SndVoiceNode *n = a0;
    if (func_00373A50(a0)) {
        if (n->count >= 2) {
            ForwardCollectionItems_374820(a0, a2, a1);
        } else {
            func_00374120(a0, a2, a1);
        }
    }
}

__attribute__((section(".text.UpdateSequenceState_373708")))
void UpdateSequenceState_373708(void *a0, int a1, int a2) {
    if (func_00373A50(a0)) {
        if (func_00373B20(a0) != 1) {
            func_00374148(a0, a1, a2);
        }
    }
}

__attribute__((section(".text.GetSequenceResult_373770")))
int GetSequenceResult_373770(void *a0) {
    if (!func_00373A50(a0)) {
        return 0;
    }
    if (func_00373B20(a0) != 1) {
        return func_00374170(a0);
    }
    return func_003748A8(a0);
}

__attribute__((section(".text.IsSequenceFlagSet_3737C8")))
int IsSequenceFlagSet_3737C8(void *a0, int a1) {
    SndVoiceNode *n = a0;
    if (!func_00373A50(a0)) {
        return 0;
    }
    return (n->flags & a1) != 0;
}

__attribute__((section(".text.SetSequenceFlags_373810")))
void SetSequenceFlags_373810(void *a0, int a1) {
    SndVoiceNode *n = a0;
    if (func_00373A50(a0)) {
        n->flags |= a1;
    }
}

__attribute__((section(".text.GetSequenceBlendWeight_373938")))
float GetSequenceBlendWeight_373938(void *a0, int a1) {
    SndVoiceNode *n = a0;
    float r;
    if (!func_00373A50(a0)) {
        r = 0.0f;
    } else if (func_00373B20(a0) == 1) {
        r = n->u.two.target[a1];
    } else {
        r = n->u.one.target;
    }
    return r;
}

__attribute__((section(".text.SetSequenceBlendWeight_3739A0")))
void SetSequenceBlendWeight_3739A0(void *a0, int a1, float f) {
    SndVoiceNode *n = a0;
    if (!func_00373A50(a0)) {
        return;
    }
    if (func_00373B20(a0) == 1) {
        n->u.two.levelTarget = f;
        if (a1 == 1) {
            n->u.two.level = f;
        }
    } else {
        n->u.one.levelTarget = f;
        if (a1 == 1) {
            n->u.one.level = f;
        }
    }
}

__attribute__((section(".text.SetSequenceParam_373A18")))
void SetSequenceParam_373A18(void *a0, int a1) {
    SndVoiceNode *n = a0;
    if (func_00373A50(a0)) {
        n->wait = a1;
    }
}

__attribute__((section(".text.GetSequenceHandle_373B68")))
int GetSequenceHandle_373B68(void *a0) {
    SndVoiceNode *n = a0;
    int t;
    if (!func_00373A50(a0)) {
        return 0;
    }
    t = func_00373B20(a0);
    if (t == 1) {
        return n->unk10;
    }
    return n->unk10;
}

__attribute__((section(".text.FreeSequenceNode_373D48")))
void FreeSequenceNode_373D48(int *a0) {
    int *n = a0;
    if (n[0] != 0) {
        ADXT_Destroy(n[0]);
        func_0031C928(n[1], &D_00754210);
    }
}

__attribute__((section(".text.ClearSequenceNode_374318")))
void ClearSequenceNode_374318(int *a0) {
    int *n = a0;
    if (n[0] != 0) {
        func_0032D6F0(n[0]);
        func_0031C928(n[1], &D_00754210);
    }
}
