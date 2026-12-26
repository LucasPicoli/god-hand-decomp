extern int Forward33B658_3403C8(void);
extern void pl2enc_Encode(void *, int, void *, void *);
extern int Forward33B670_3403E0(void);

__attribute__((section(".text.PL2ENC_Encode")))
void PL2ENC_Encode(void *object, short index, void *third, void *fourth)
{
    Forward33B658_3403C8();
    pl2enc_Encode(object, index, third, fourth);
    Forward33B670_3403E0();
}
