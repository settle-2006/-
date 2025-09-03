/****************************************************************
 *  stainless_calculator.c
 *  不锈钢多型材理论重量计算器
 *  支持: 板、圆钢、六角钢、方钢、扁钢、角钢、圆管、方管、矩形管
 *  编译: gcc stainless_calculator.c -o stainless
 ****************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* ----------------------------------------------------------
 *  根据钢种返回密度值
 * ----------------------------------------------------------*/
static double get_density(const char *grade)
{
    /* 7.93 组 */
    if (strstr("201,202,301,302,304,304L,305,321", grade))
        return 7.93;
    /* 7.75 组 */
    if (strstr("405,410,420,420J2,430,431", grade))
        return 7.75;
    /* 7.98 组 */
    if (strstr("309S,310S,316,316L,316Ti,347", grade))
        return 7.98;
    /* 未知则按最常用的 304 */
    return 7.93;
}

/* ----------------------------------------------------------
 *  菜单
 * ----------------------------------------------------------*/
static void menu(void)
{
    puts("\n========== 不锈钢理论重量计算器 =========");
    puts("1  不锈钢板");
    puts("2  不锈钢圆钢");
    puts("3  不锈钢六角钢");
    puts("4  不锈钢方钢");
    puts("5  不锈钢扁钢");
    puts("6  不锈钢角钢");
    puts("7  不锈钢圆管");
    puts("8  不锈钢方管");
    puts("9  不锈钢矩形管");
    puts("0  退出");
    printf("请选择型材类型: ");
}

/* ----------------------------------------------------------
 *  各型材计算函数
 * ----------------------------------------------------------*/
static void plate(void)
{
    double t, w, l;
    char grade[16];
    printf("厚度(mm) 宽度(mm) 长度(mm): ");
    scanf("%lf%lf%lf", &t, &w, &l);
    printf("钢种(如304): ");
    scanf("%15s", grade);
    double rho = get_density(grade);
    double kg = t * w * l * rho / 1e6;   /* 公式：t*w*l*ρ，结果kg/张 */
    printf("理论重量: %.3f kg/张\n", kg);
}

static void rod_round(void)
{
    double d, l;
    char grade[16];
    printf("直径(mm) 长度(m): ");
    scanf("%lf%lf", &d, &l);
    printf("钢种(如304): ");
    scanf("%15s", grade);
    double factor = (strstr("410,420,430", grade)) ? 0.00609 : 0.00623;
    double kg_m = d * d * factor;        /* kg/m */
    printf("理论重量: %.3f kg/m，共 %.3f kg\n", kg_m, kg_m * l);
}

static void hex(void)
{
    double s, l;
    printf("对边(mm) 长度(m): ");
    scanf("%lf%lf", &s, &l);
    double kg_m = s * s * 0.00686;
    printf("理论重量: %.3f kg/m，共 %.3f kg\n", kg_m, kg_m * l);
}

static void square_bar(void)
{
    double a, l;
    printf("边宽(mm) 长度(m): ");
    scanf("%lf%lf", &a, &l);
    double kg_m = a * a * 0.00793;
    printf("理论重量: %.3f kg/m，共 %.3f kg\n", kg_m, kg_m * l);
}

static void flat_bar(void)
{
    double t, w, l;
    printf("厚度(mm) 宽度(mm) 长度(m): ");
    scanf("%lf%lf%lf", &t, &w, &l);
    double kg_m = t * w * 0.00793;
    printf("理论重量: %.3f kg/m，共 %.3f kg\n", kg_m, kg_m * l);
}

static void angle(void)
{
    double a, t, l;
    char way;
    printf("角钢算法：\n"
           "  a) 边长*边长*7.8*0.000198\n"
           "  b) (边宽+边宽-边厚)*边厚*0.00793\n"
           "请选择(a/b): ");
    scanf(" %c", &way);
    if (way == 'a') {
        printf("边长(mm) 长度(m): ");
        scanf("%lf%lf", &a, &l);
        double kg_m = a * a * 7.8 * 0.000198;
        printf("理论重量: %.3f kg/m，共 %.3f kg\n", kg_m, kg_m * l);
    } else {
        printf("边宽(mm) 边厚(mm) 长度(m): ");
        scanf("%lf%lf%lf", &a, &t, &l);
        double kg_m = (a + a - t) * t * 0.00793;
        printf("理论重量: %.3f kg/m，共 %.3f kg\n", kg_m, kg_m * l);
    }
}

static void pipe_round(void)
{
    double od, t, l;
    printf("外径(mm) 壁厚(mm) 长度(m): ");
    scanf("%lf%lf%lf", &od, &t, &l);
    double kg_m = (od - t) * t * 0.02491;
    printf("理论重量: %.3f kg/m，共 %.3f kg\n", kg_m, kg_m * l);
}

static void pipe_square(void)
{
    double a, t, l;
    printf("外边长(mm) 壁厚(mm) 长度(m): ");
    scanf("%lf%lf%lf", &a, &t, &l);
    double kg_m = (a * 4 / 3.1415926 - t) * t * 0.02491;
    printf("理论重量: %.3f kg/m，共 %.3f kg\n", kg_m, kg_m * l);
}

static void pipe_rect(void)
{
    double a, b, t, l;
    printf("外边长1(mm) 外边长2(mm) 壁厚(mm) 长度(m): ");
    scanf("%lf%lf%lf%lf", &a, &b, &t, &l);
    double kg_m = 0.0246615 * ((a + b) * 2 / 3.1415926 - t) * t;
    printf("理论重量: %.3f kg/m，共 %.3f kg\n", kg_m, kg_m * l);
}

/* ----------------------------------------------------------
 *  主循环
 * ----------------------------------------------------------*/
int main(void)
{
    int choice;
    while (1) {
        menu();
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1: plate();        break;
            case 2: rod_round();    break;
            case 3: hex();          break;
            case 4: square_bar();   break;
            case 5: flat_bar();     break;
            case 6: angle();        break;
            case 7: pipe_round();   break;
            case 8: pipe_square();  break;
            case 9: pipe_rect();    break;
            case 0: puts("Bye!");   return 0;
            default: puts("无效选择，请重试！");
        }
    }
    return 0;
}
