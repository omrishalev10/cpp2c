#include <stdio.h>
#include <stdlib.h>

/* Template translation */
#define MAX_FUNC(T)                          \
    T Max_##T(const T t1, const T t2)        \
    {                                        \
        return (t1 > t2) ? t1 : t2;          \
    }

MAX_FUNC(int)
MAX_FUNC(float)
    
/* global counter of PublicTransport existing instances */ 
int g_pt_count = 0;

/* structs forward declarations */
/* Privates */
typedef struct PrivatePublicTransport PrivatePublicTransport;
typedef struct PrivateMinibus PrivateMinibus;
typedef struct PrivatePublicConvoy PrivatePublicConvoy;

/* Publics */
typedef struct PublicTransport PublicTransport;
typedef struct Minibus Minibus;
typedef struct ArmyMinibus ArmyMinibus;
typedef struct Taxi Taxi;
typedef struct SpecialTaxi SpecialTaxi;
typedef struct PublicConvoy PublicConvoy;

/* Virtual Tables */
typedef struct PublicTransportVTable PublicTransportVTable;
typedef struct MinibusVTable MinibusVTable;
typedef struct ArmyMinibusVTable ArmyMinibusVTable;
typedef struct TaxiVTable TaxiVTable;
typedef struct SpecialTaxiVTable SpecialTaxiVTable;
typedef struct PublicConvoyVTable PublicConvoyVTable;

/* Functions Pointers */
typedef void (*pt_func_ptr)(PublicTransport *);
typedef void (*wash_func_ptr)(Minibus *, int);

/* PublicTransport Forward declarations */
void PublicTransportCtor(PublicTransport* this_);
void PublicTransportCopyCtor(PublicTransport* this_, const PublicTransport* other_);
void PublicTransportDtor(PublicTransport* this_);
void PublicTransportDisplay(PublicTransport* this_);
void PublicTransportPrintCount();
void InitPublicTransportVTable(PublicTransport* this_);
void InitPublicTransport(PublicTransport* this_);

/* Minibus Forward declarations */
void MinibusCtor(Minibus* this_);
void MinibusCopyCtor(Minibus* this_, const Minibus* other_);
void MinibusDisplay(Minibus* this_);
void MinibusDtor(Minibus* this_);
void MinibusWash(Minibus* this_, int time_);
void InitMinibus(Minibus* this_);
void InitMinibusVTable(Minibus* this_);

/* ArmyMinibus Forward declarations */
void ArmyMinibusCtor(ArmyMinibus* this_);
void ArmyMinibusCopyCtor(ArmyMinibus* this_, const ArmyMinibus* other_);
void ArmyMinibusDtor(ArmyMinibus* this_);
void InitArmyMinibusVTable(ArmyMinibus* this_);

/* Taxi Forward declarations */
void TaxiCtor(Taxi* this_);
void TaxiCopyCtor(Taxi* this_, const Taxi* other_);
void TaxiDtor(Taxi* this_);
void TaxiDisplay(Taxi* this_);
void InitTaxiVTable(Taxi* this_);

/* Special Taxi Forward declarations */
void SpecialTaxiCtor(SpecialTaxi* this_);
void SpecialTaxiCopyCtor(SpecialTaxi* this_, const SpecialTaxi* other_);
void SpecialTaxiDtor(SpecialTaxi* this_);
void SpecialTaxiDisplay(SpecialTaxi* this_);
void InitSpecialTaxiVTable(SpecialTaxi* this_);

/* PublicConvoy Forward declarations */
void PublicConvoyCtor(PublicConvoy* this_);
void PublicConvoyCopyCtor(PublicConvoy* this_, const PublicConvoy* other_);
void PublicConvoyDtor(PublicConvoy* this_);
void PublicConvoyDisplay(PublicConvoy* this_);
void InitPublicConvoyVTable(PublicConvoy* this_);

/* Non-member Functions */
void PublicTransportPrintInfo(PublicTransport* pt_);
void PublicTransportCountPrintInfo();
void MinibusWashPrintInfo(Minibus* m_);
void MinibusPrintInfo(PublicTransport* ret_, int i_);
void TaxiDisplayIMP(Taxi taxi_);

/* PublicTransport Structs definitions */ 
struct PrivatePublicTransport
{
    int m_license_plate;
};

struct PublicTransport
{
    PublicTransportVTable* m_vptr;
    PrivatePublicTransport m_private_pt;
};

/* Minibus Structs definitions */ 
struct PrivateMinibus
{
    int m_num_seats;    
};

struct Minibus 
{
    PublicTransport m_pt;
    PrivateMinibus m_private_minibus;
};

/* ArmyMinibus Structs definitions */
struct ArmyMinibus
{
    Minibus m_army_minibus;
};

/* Taxi Structs definitions */
struct Taxi
{
   PublicTransport m_pt; 
};

/* Special Taxi Structs definitions */
struct SpecialTaxi
{
    Taxi m_special_taxi;
};

/* PublicConvoy structs definitions */
struct PrivatePublicConvoy
{
    PublicTransport* m_pt1;
    PublicTransport* m_pt2;
    Minibus m_m;
    Taxi m_t;
};
struct PublicConvoy
{
    PublicTransport m_pt; 
    PrivatePublicConvoy m_private_convoy;
};


/* Virtual Tables definitions */
struct PublicTransportVTable
{
    void (*dtor)(PublicTransport*);    
    void (*display)(PublicTransport*);    
} pt_vtable = { PublicTransportDtor, PublicTransportDisplay };

struct MinibusVTable
{
    PublicTransportVTable m_transport_vtable; 
    void (*wash)(Minibus *, int);
} minibus_vtable = { {(pt_func_ptr)MinibusDtor, (pt_func_ptr)MinibusDisplay}, MinibusWash };

struct ArmyMinibusVTable
{
    MinibusVTable minibus_vtable;
} army_minibus_vtable = { { {(pt_func_ptr)ArmyMinibusDtor, (pt_func_ptr)MinibusDisplay}, MinibusWash } };

struct TaxiVTable
{
    PublicTransportVTable m_transport_vtable;
} taxi_vtable = { {(pt_func_ptr)TaxiDtor, (pt_func_ptr)TaxiDisplay} };

struct SpecialTaxiVTable
{
    TaxiVTable m_taxi_vtable;
} sp_taxi_vtable = { {{(pt_func_ptr)SpecialTaxiDtor, (pt_func_ptr)SpecialTaxiDisplay}} };

struct PublicConvoyVTable
{
    PublicTransportVTable m_transport_vtable;
} public_convoy_vtable = { {(pt_func_ptr)PublicConvoyDtor, (pt_func_ptr)PublicConvoyDisplay} };

/******************************* Main *******************************/
int main()
{
    Minibus m1; /* 1 */
    PublicTransport print_info_ret; /* 3 */
    PublicTransport* array[3]; /* 4 */
    int i = 0;
    PublicTransport arr2[3]; /* 7 */
    Minibus m7; /* 7 */
    Taxi t7; /* 7 */
    Minibus m11; /* 11 */
    Minibus arr3[4]; /* 13 */
    Taxi* arr4 = (Taxi*)malloc(4 * sizeof(Taxi)); /* 14 */
    SpecialTaxi st18; /* 18 */
    Taxi t18; /* 18 - for Copying the special taxi into taxi for displaying taxi */
    ArmyMinibus* army_minibus = (ArmyMinibus*)malloc(sizeof(ArmyMinibus)); /* 20 */
    PublicConvoy* ts24 = (PublicConvoy*)malloc(sizeof(PublicConvoy)); /* 24 */
    PublicConvoy* ts25 = (PublicConvoy*)malloc(sizeof(PublicConvoy)); /* 25 */

    /* 1 */
    MinibusCtor(&m1);
    
    /* 2 */
    MinibusWashPrintInfo(&m1);

    /* 3 */
    MinibusPrintInfo(&print_info_ret, 5);
    PublicTransportDisplay(&print_info_ret);
    PublicTransportDtor(&print_info_ret);
    
    /* 4 */
    array[0] = (PublicTransport*)malloc(sizeof(Minibus));
    MinibusCtor((Minibus*)array[0]);
    array[1] = (PublicTransport*)malloc(sizeof(Taxi));
    TaxiCtor((Taxi*)array[1]);
    array[2] = (PublicTransport*)malloc(sizeof(Minibus));
    MinibusCtor((Minibus*)array[2]);

    /* 5 */
    for(i = 0 ; i < 3; ++i)
    {
        array[i]->m_vptr->display(array[i]);
    }

    /* 6 */
    for(i = 0 ; i < 3; ++i)
    {
        array[i]->m_vptr->dtor(array[i]);
        free(array[i]);
    }

    /* 7 */
    MinibusCtor(&m7);
    PublicTransportCopyCtor(&arr2[0], &m7.m_pt);
    TaxiCtor(&t7);
    PublicTransportCopyCtor(&arr2[1], &t7.m_pt);
    PublicTransportCtor(&arr2[2]);
    TaxiDtor(&t7);
    MinibusDtor(&m7);

    /* 8 */
    for(i = 0; i < 3; ++i)
    {
        arr2[i].m_vptr->display(&arr2[i]);
    }   

    /* 9 */
    PublicTransportPrintInfo(&arr2[0]);
    
    /* 10 */
    PublicTransportPrintCount();

    /* 11 */
    MinibusCtor(&m11);

    /* 12 */
    PublicTransportPrintCount();
    
    /* 13 */
    for(i = 0; i < 4; ++i)
    {
        MinibusCtor(&arr3[i]);
    }

    /* 14 - used malloc UP */
    for(i = 0; i < 4; ++i)
    {
        TaxiCtor(&arr4[i]);
    }

    /* 15 */
    for(i = 3; i >= 0; --i)
    {
        TaxiDtor(&arr4[i]);
    }

    /* 16 + 17 */
    printf("%d\n",Max_int(1,2));
    printf("%.0f\n",Max_float(1,2.0f));

    /* 18 */
    SpecialTaxiCtor(&st18);

    /* 19 */
    TaxiCopyCtor(&t18, &st18.m_special_taxi);
    TaxiDisplay(&t18);
    TaxiDtor(&t18);

    /* 24 */
    PublicConvoyCtor(ts24);

    /* 25 */
    PublicConvoyCopyCtor(ts25, ts24);

    /* 26 */
    ((PublicConvoyVTable*)ts24->m_pt.m_vptr)->m_transport_vtable.display((PublicTransport*)ts24);
    
    /* 27 */
    ((PublicConvoyVTable*)ts25->m_pt.m_vptr)->m_transport_vtable.display((PublicTransport*)ts25);

    /* 28 */
    PublicConvoyDtor(ts24);
    free(ts24);

    /* 29 */
    ((PublicConvoyVTable*)ts25->m_pt.m_vptr)->m_transport_vtable.display((PublicTransport*)ts25);
    
    /* 30 */
    PublicConvoyDtor(ts25);
    free(ts25);

    /* 20 */
    ArmyMinibusCtor(army_minibus);

    /* 21 */
    army_minibus->m_army_minibus.m_pt.m_vptr->display((PublicTransport*)&army_minibus->m_army_minibus);
   
    /* 22 */
    ((ArmyMinibusVTable*)army_minibus->m_army_minibus.m_pt.m_vptr)->minibus_vtable.wash(&army_minibus->m_army_minibus, 5);
   
    /* 23 */
    ArmyMinibusDtor(army_minibus);

    /* Destructors for ending scope */
    SpecialTaxiDtor(&st18);
    for(i = 3; i >= 0; --i)
    {
        MinibusDtor(&arr3[i]);
    }
    MinibusDtor(&m11);  
    PublicTransportDtor(&arr2[2]);
    PublicTransportDtor(&arr2[1]);
    PublicTransportDtor(&arr2[0]);
    MinibusDtor(&m1);  
    return 0;
}


/* Functions implementations */ 
/* PublicTransport */ 
void PublicTransportCtor(PublicTransport* this_)
{
    InitPublicTransportVTable(this_);
    InitPublicTransport(this_);
    printf("PublicTransport::Ctor() %d\n", this_->m_private_pt.m_license_plate);
}

void PublicTransportCopyCtor(PublicTransport* this_, const PublicTransport* other_)
{
    (void)other_;
    InitPublicTransportVTable(this_);
    InitPublicTransport(this_);
    printf("PublicTransport::CCtor() %d\n", this_->m_private_pt.m_license_plate);
}

void PublicTransportDtor(PublicTransport* this_)
{
    (void)this_;
    --g_pt_count;
    printf("PublicTransport::Dtor() %d\n", this_->m_private_pt.m_license_plate);
}

void PublicTransportDisplay(PublicTransport* this_)
{
    (void)this_;
    printf("PublicTransport::display(): %d\n", this_->m_private_pt.m_license_plate);
}

void PublicTransportPrintCount()
{
    printf("s_count: %d\n", g_pt_count);
}

void InitPublicTransport(PublicTransport* this_)
{
    ++g_pt_count;
    this_->m_private_pt.m_license_plate = g_pt_count; 
}

void InitPublicTransportVTable(PublicTransport* this_)
{
    this_->m_vptr = &pt_vtable;
}

/* Minibus */
void MinibusCtor(Minibus* this_)
{
    PublicTransportCtor(&this_->m_pt);
    InitMinibusVTable(this_);
    InitMinibus(this_);
    printf("Minibus::Ctor()\n");
}

void MinibusCopyCtor(Minibus* this_, const Minibus* other_)
{
    (void)other_;
    PublicTransportCopyCtor(&this_->m_pt, &other_->m_pt);
    InitMinibusVTable(this_);
    InitMinibus(this_);
    printf("Minibus::CCtor()\n");
}

void MinibusDtor(Minibus* this_)
{
    printf("Minibus::Dtor()\n");
    PublicTransportDtor(&this_->m_pt);
}

void MinibusDisplay(Minibus* this_)
{
    printf("Minibus::display() ID: %d ", this_->m_pt.m_private_pt.m_license_plate);
    printf("num seats: %d\n", this_->m_private_minibus.m_num_seats);
}

void MinibusWash(Minibus* this_, int time_)
{
    printf("Minibus::wash(%d) ID: %d\n", time_, this_->m_pt.m_private_pt.m_license_plate);
}

void InitMinibus(Minibus* this_)
{
    this_->m_private_minibus.m_num_seats = 20;
}

void InitMinibusVTable(Minibus* this_)
{
    this_->m_pt.m_vptr = (PublicTransportVTable*)&minibus_vtable;
}

/* ArmyMinibus */
void ArmyMinibusCtor(ArmyMinibus* this_)
{
    MinibusCtor(&this_->m_army_minibus);
    InitArmyMinibusVTable(this_);
    printf("ArmyMinibus::Ctor()\n");
}

void ArmyMinibusCopyCtor(ArmyMinibus* this_, const ArmyMinibus* other_)
{
    (void)other_;
    MinibusCopyCtor(&this_->m_army_minibus, &other_->m_army_minibus);
    InitArmyMinibusVTable(this_);
    printf("ArmyMinibus::CCtor()\n");
}

void ArmyMinibusDtor(ArmyMinibus* this_)
{
    printf("ArmyMinibus::Dtor()\n");
    MinibusDtor(&this_->m_army_minibus);
}

void InitArmyMinibusVTable(ArmyMinibus* this_)
{
    this_->m_army_minibus.m_pt.m_vptr = (PublicTransportVTable*)&army_minibus_vtable;
}

/* Taxi */
void TaxiCtor(Taxi* this_)
{
    PublicTransportCtor(&this_->m_pt);
    InitTaxiVTable(this_);
    printf("Taxi::Ctor()\n");
}

void TaxiCopyCtor(Taxi* this_, const Taxi* other_)
{
    PublicTransportCopyCtor(&this_->m_pt, &other_->m_pt);
    InitTaxiVTable(this_);
    printf("Taxi::CCtor()\n");
}

void TaxiDtor(Taxi* this_)
{
    printf("Taxi::Dtor()\n");
    PublicTransportDtor(&this_->m_pt);
}

void TaxiDisplay(Taxi* this_)
{
    printf("Taxi::display() ID: %d\n", this_->m_pt.m_private_pt.m_license_plate);
}

void InitTaxiVTable(Taxi* this_)
{
    this_->m_pt.m_vptr = (PublicTransportVTable*)&taxi_vtable;
}

/* Special Taxi */
void SpecialTaxiCtor(SpecialTaxi* this_)
{
    TaxiCtor(&this_->m_special_taxi);
    InitSpecialTaxiVTable(this_);
    printf("SpecialTaxi::Ctor()\n");
}

void SpecialTaxiCopyCtor(SpecialTaxi* this_, const SpecialTaxi* other_)
{
    TaxiCopyCtor(&this_->m_special_taxi, &other_->m_special_taxi);    
    InitSpecialTaxiVTable(this_);
    printf("SpecialTaxi::CCtor()\n");
}

void SpecialTaxiDtor(SpecialTaxi* this_)
{
    printf("SpecialTaxi::Dtor()\n");
    TaxiDtor(&this_->m_special_taxi);
}

void SpecialTaxiDisplay(SpecialTaxi* this_)
{
    printf("SpecialTaxi::display() ID: %d\n", this_->m_special_taxi.m_pt.m_private_pt.m_license_plate);
}

void InitSpecialTaxiVTable(SpecialTaxi* this_)
{
    this_->m_special_taxi.m_pt.m_vptr = (PublicTransportVTable*)&sp_taxi_vtable;
}

/* PublicConvoy */
void PublicConvoyCtor(PublicConvoy* this_)
{
    PublicTransportCtor(&this_->m_pt); /* Base class */
    InitPublicConvoyVTable(this_); /* VTable */
    
    /* PublicTransport *m_pt1 */
    this_->m_private_convoy.m_pt1 = (PublicTransport*)malloc(sizeof(Minibus));
    MinibusCtor((Minibus*)this_->m_private_convoy.m_pt1);

    /* PublicTransport *m_pt2 */
    this_->m_private_convoy.m_pt2 = (PublicTransport*)malloc(sizeof(Taxi));
    TaxiCtor((Taxi*)this_->m_private_convoy.m_pt2);

    /* Minibus m_m */
    MinibusCtor(&this_->m_private_convoy.m_m);

    /* Taxi m_t */
    TaxiCtor(&this_->m_private_convoy.m_t);
    printf("PublicConvoy::Ctor()\n");
}

void PublicConvoyCopyCtor(PublicConvoy* this_, const PublicConvoy* other_)
{
    PublicTransportCopyCtor(&this_->m_pt, &other_->m_pt);
    InitPublicConvoyVTable(this_); /* VTable */

    this_->m_private_convoy.m_pt1 = (PublicTransport*)malloc(sizeof(Minibus));
    MinibusCopyCtor((Minibus*)this_->m_private_convoy.m_pt1, (Minibus*)other_->m_private_convoy.m_pt1);
    
    this_->m_private_convoy.m_pt2 = (PublicTransport*)malloc(sizeof(Taxi));
    TaxiCopyCtor((Taxi*)this_->m_private_convoy.m_pt2, (Taxi*)other_->m_private_convoy.m_pt2);
    
    MinibusCopyCtor(&this_->m_private_convoy.m_m, &other_->m_private_convoy.m_m);
    TaxiCopyCtor(&this_->m_private_convoy.m_t, &other_->m_private_convoy.m_t);

    printf("PublicConvoy::CCtor()\n");
}

void PublicConvoyDtor(PublicConvoy* this_)
{
    printf("PublicConvoy::Dtor()\n");
    
    /* First allocated member */
    MinibusDtor((Minibus*)this_->m_private_convoy.m_pt1); 
    free(this_->m_private_convoy.m_pt1);
    
    /* Second allocated member */
    TaxiDtor((Taxi*)this_->m_private_convoy.m_pt2);
    free(this_->m_private_convoy.m_pt2);
    
    /* 2 Non-allocated memebers */
    TaxiDtor(&this_->m_private_convoy.m_t);
    MinibusDtor(&this_->m_private_convoy.m_m);
    
    /* Base member */
    PublicTransportDtor(&this_->m_pt);
}


void PublicConvoyDisplay(PublicConvoy* this_)
{
    /* ((MinibusVTable*)this_->m_private_convoy.m_pt1)->m_transport_vtable.display(&this_->m_private_convoy.m_pt1);
    ((TaxiVTable*)this_->m_private_convoy.m_pt1)->m_transport_vtable.display(&this_->m_private_convoy.m_pt2); */

    /* Call the display function for m_pt1 (Minibus) */
    ((PublicTransportVTable*)this_->m_private_convoy.m_pt1->m_vptr)->display(this_->m_private_convoy.m_pt1);
    
    /* Call the display function for m_pt2 (Taxi) */
    ((PublicTransportVTable*)this_->m_private_convoy.m_pt2->m_vptr)->display(this_->m_private_convoy.m_pt2);

    /* Call the display function for m_m (Minibus) */
    MinibusDisplay(&this_->m_private_convoy.m_m);

    /* Call the display function for m_t (Taxi) */
    TaxiDisplay(&this_->m_private_convoy.m_t);
}

void InitPublicConvoyVTable(PublicConvoy* this_)
{
    this_->m_pt.m_vptr = (PublicTransportVTable*)&public_convoy_vtable;
}

/* Non-Member Functions */
void PublicTransportPrintInfo(PublicTransport* pt_)
{
    pt_->m_vptr->display(pt_);
}

void PublicTransportCountPrintInfo()
{
    PublicTransportPrintCount();
}

void MinibusWashPrintInfo(Minibus* m_)
{
    ((MinibusVTable*)m_->m_pt.m_vptr)->wash(m_, 3);
}

void MinibusPrintInfo(PublicTransport* ret_, int i_)
{
    Minibus m;
    (void)i_;

    MinibusCtor(&m);
    
    printf("print_info(int i)\n");
    
    MinibusDisplay(&m);
    PublicTransportCopyCtor(ret_, &m.m_pt);
    
    MinibusDtor(&m);
}

void TaxiDisplayIMP(Taxi taxi_)
{
    TaxiDisplay(&taxi_);
}