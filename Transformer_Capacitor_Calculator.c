#include <stdio.h>

// ประกาศฟังก์ชัน
float calculateFullLoad(float kVA);
float calculateBreaker(float fullLoad);
float calculateCapacitor(float kVA);
float calculateCapacitorFuse(float stepKvar);
float calculateCapacitorBreaker(float capacitor);

void displaySummary(float kVA, float fullLoad,
                    float breaker, float capacitor,
                    float capBreaker, int steps,
                    float stepKvar);

int main()
{
    int choice;
    int stepChoice;
    int steps;

    float kVA;
    float fullLoad;
    float breaker;
    float capacitor;
    float capBreaker;
    float stepKvar;
    float fuse;

    // เลือกขนาดหม้อแปลง
    printf("====================================\n");
    printf(" Transformer & Capacitor Calculator\n");
    printf("====================================\n");

    printf("\nTransformer Size Selection\n");
    printf("---------------------------\n");
    printf("1.  250 kVA\n");
    printf("2.  315 kVA\n");
    printf("3.  400 kVA\n");
    printf("4.  500 kVA\n");
    printf("5.  630 kVA\n");
    printf("6.  750 kVA\n");
    printf("7.  800 kVA\n");
    printf("8.  1000 kVA\n");
    printf("9.  1250 kVA\n");
    printf("10. 1500 kVA\n");
    printf("11. 1600 kVA\n");
    printf("12. 2000 kVA\n");
    printf("13. 2500 kVA\n");
    printf("14. 3000 kVA\n");

    printf("\nSelect Transformer Size = ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1: kVA = 250; break;
        case 2: kVA = 315; break;
        case 3: kVA = 400; break;
        case 4: kVA = 500; break;
        case 5: kVA = 630; break;
        case 6: kVA = 750; break;
        case 7: kVA = 800; break;
        case 8: kVA = 1000; break;
        case 9: kVA = 1250; break;
        case 10: kVA = 1500; break;
        case 11: kVA = 1600; break;
        case 12: kVA = 2000; break;
        case 13: kVA = 2500; break;
        case 14: kVA = 3000; break;

        default:
            printf("\nInvalid Choice!\n");
            return 0;
    }

    // คำนวณ Full Load Current
    fullLoad = calculateFullLoad(kVA);

    // คำนวณ Main Breaker หม้อแปลง
    breaker = calculateBreaker(fullLoad);

    // คำนวณ Capacitor Bank
    capacitor = calculateCapacitor(kVA);

    // เลือกจำนวน Capacitor Steps
    printf("\nCapacitor Bank Step Selection\n");
    printf("-----------------------------\n");

    if(kVA <= 500)
    {
        printf("1. 3 Steps\n");
        printf("2. 4 Steps\n");
        printf("3. 6 Steps\n");

        printf("\nSelect Step = ");
        scanf("%d", &stepChoice);

        switch(stepChoice)
        {
            case 1: steps = 3; break;
            case 2: steps = 4; break;
            case 3: steps = 6; break;

            default:
                printf("\nInvalid Choice!\n");
                return 0;
        }
    }
    else
    {
        printf("1. 6 Steps\n");
        printf("2. 8 Steps\n");
        printf("3. 10 Steps\n");
        printf("4. 12 Steps\n");

        printf("\nSelect Step = ");
        scanf("%d", &stepChoice);

        switch(stepChoice)
        {
            case 1: steps = 6; break;
            case 2: steps = 8; break;
            case 3: steps = 10; break;
            case 4: steps = 12; break;

            default:
                printf("\nInvalid Choice!\n");
                return 0;
        }
    }

    // คำนวณ Capacitor ต่อ Step
    stepKvar = capacitor / steps;

    // คำนวณ Main Breaker Capacitor Bank
    capBreaker = calculateCapacitorBreaker(capacitor);

    // แสดงผลสรุป
    displaySummary(kVA, fullLoad, breaker,
                   capacitor, capBreaker,
                   steps, stepKvar);

    // แสดง Fuse ของแต่ละ Step
    printf("\nCapacitor Fuse Details\n");
    printf("----------------------\n");

    for(int i = 1; i <= steps; i++)
    {
        fuse = calculateCapacitorFuse(stepKvar);

        printf("Step %d = %.2f kVAr, Fuse = %.0f A\n",
               i, stepKvar, fuse);
    }

    return 0;
}

// ฟังก์ชันคำนวณ Full Load Current
float calculateFullLoad(float kVA)
{
    float fullLoad;

    fullLoad = (kVA * 1000) / (1.732 * 400);

    return fullLoad;
}

// ฟังก์ชันเลือก Main Breaker หม้อแปลง
// เลือกพิกัดมาตรฐานที่ต่ำกว่า Full Load
float calculateBreaker(float fullLoad)
{
    float breakerSize[] = {
        100, 125, 160, 200, 250, 315,
        400, 500, 630, 800, 1000, 1250,
        1600, 2000, 2500, 3200, 4000,
        5000, 6300
    };

    for(int i = 18; i >= 0; i--)
    {
        if(breakerSize[i] < fullLoad)
        {
            return breakerSize[i];
        }
    }

    return 0;
}

// ฟังก์ชันคำนวณ Capacitor Bank
float calculateCapacitor(float kVA)
{
    return kVA * 0.30;
}

// ฟังก์ชันคำนวณ Fuse ต่อ Step
float calculateCapacitorFuse(float stepKvar)
{
    float current;
    float fuseCurrent;

    float fuseSize[] = {
        6, 10, 16, 20, 25, 32, 40, 50,
        63, 80, 100, 125, 160, 200, 250,
        315, 400, 500, 630, 800, 1000
    };

    current = (stepKvar * 1000) / (1.732 * 400);

    fuseCurrent = current * 1.5;

    for(int i = 0; i < 21; i++)
    {
        if(fuseSize[i] >= fuseCurrent)
        {
            return fuseSize[i];
        }
    }

    return 0;
}

// ฟังก์ชันคำนวณ Main Breaker Capacitor Bank
float calculateCapacitorBreaker(float capacitor)
{
    float current;
    float breakerCurrent;

    float breakerSize[] = {
        100, 125, 160, 200, 250, 315,
        400, 500, 630, 800, 1000, 1250,
        1600, 2000, 2500, 3200, 4000,
        5000, 6300
    };

    current = (capacitor * 1000) / (1.732 * 400);

    breakerCurrent = current * 1.5;

    for(int i = 0; i < 19; i++)
    {
        if(breakerSize[i] >= breakerCurrent)
        {
            return breakerSize[i];
        }
    }

    return 0;
}

// ฟังก์ชันแสดงผลสรุป
void displaySummary(float kVA, float fullLoad,
                    float breaker, float capacitor,
                    float capBreaker, int steps,
                    float stepKvar)
{
    printf("\n====================================\n");
    printf("        CALCULATION SUMMARY\n");
    printf("====================================\n");

    printf("Transformer Size = %.0f kVA\n", kVA);
    printf("Full Load Current = %.2f A\n", fullLoad);

    if(breaker == 0)
        printf("Transformer Main Breaker = Not Available\n");
    else
        printf("Transformer Main Breaker = %.0f A\n", breaker);

    printf("\nCapacitor Bank = %.2f kVAr\n", capacitor);
    printf("Number of Steps = %d Steps\n", steps);
    printf("Capacitor per Step = %.2f kVAr\n", stepKvar);

    if(capBreaker == 0)
        printf("Capacitor Main Breaker = Not Available\n");
    else
        printf("Capacitor Main Breaker = %.0f A\n", capBreaker);

    printf("====================================\n");
}
