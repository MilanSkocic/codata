#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "codata.h"
#include "re.h"

#define VERSION_SIZE 256
#define PATTERN_SIZE 512

struct option_t {char *s; char *l; char *arg; char *help;};
static const char fmt_all[] = "%-60s%-+24.16e%5s%-+24.16e%-15s\n";
static const char fmt_a[] = "%-+24.16e\n";
static const char fmt_e[] = "%-+24.16e\n";



//----------------------------------------------------------------------
// FUNCTION: VERSION_TEXT()
//----------------------------------------------------------------------
//{{{
static void version_text(){
    char v[VERSION_SIZE];
    v[VERSION_SIZE] = '\0';
    strcpy(v, "codata ");
    strcat(v, codata_version());
    strcat(v, "\n\n");
    strcat(v, "Copyright (c) 2022 Milan Skocic\n");
    strcat(v, "License MIT\n");
    strcat(v, "\n");
    strcat(v, "Written by Milan Skocic\n");
    printf("%s", v);
}
//}}}
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// FUNCTION USAGE_TEXT()
//----------------------------------------------------------------------
//{{{
static void usage_text(int help){
    printf("%s\n", "Usage: codata [OPTION]... [ARG]...");
    if(help){
        printf("%s\n", "Try \'codata -h|--help\' for more information.");
    }
}

static void help_text(struct option_t *options){
    int i=0;
    char buf[64];
    usage_text(0);
    printf("%s\n", "codata - fundamental physical constants.");
    printf("%s\n", "");
    while(options[i].s != NULL){
        buf[0] = '\0';
        strcat(buf, options[i].s);
        if(options[i].l != NULL){
            strcat(buf, ", ");
            strcat(buf, options[i].l);
        }
        if(options[i].arg != NULL){
            strcat(buf, " ");
            strcat(buf, options[i].arg);
        }
        printf("  %-24s", buf);
        printf("%-s\n", options[i].help);
        i++;
    }
    printf("%s\n", "");
}
//}}}
//----------------------------------------------------------------------


//----------------------------------------------------------------------
// FUNCTION LONG2SHORT()
//----------------------------------------------------------------------
//{{{
static char *long2short(char *option, struct option_t *options){
    int i=0;
    if(option==NULL){return NULL;}
    if(strlen(option)<3){return option;}
    if(!((option[0]=='-') && (option[1]=='-'))){return option;}

    while(options[i].s!=NULL){
        if(strcmp(option, options[i].l)==0){return options[i].s;}
        else{i++;}
    }
    return option;
}
//}}}
//----------------------------------------------------------------------


//----------------------------------------------------------------------
// FUNCTION PRINT_ALL()
//----------------------------------------------------------------------
//{{{
static void print_all(const struct codata_constant_type **cc, const char *pattern, int *a, int *e){
    int i=0; 
    int len;
    const char *fmt;

    fmt = fmt_all;
    if(*a){fmt=fmt_a;}
    if(*e){fmt=fmt_e;}

    while(cc[i]!=NULL){
        if(pattern == NULL){
            if(*a){
                printf(fmt, cc[i]->value);
            }else if(*e){
                printf(fmt, cc[i]->uncertainty);
            }else{
                printf(fmt, cc[i]->name, cc[i]->value, " +/- ", cc[i]->uncertainty, cc[i]->unit);
            }
        }else{
            if(re_match(pattern, cc[i]->name, &len) != -1) {
                if(*a){
                    printf(fmt, cc[i]->value);
                }else if(*e){
                    printf(fmt, cc[i]->uncertainty);
                }else{
                    printf(fmt, cc[i]->name, cc[i]->value, " +/- ", cc[i]->uncertainty, cc[i]->unit);
                }
            }
        }
        i++;
    }
}
//}}}
//----------------------------------------------------------------------


//----------------------------------------------------------------------
// FUNCTION: MAIN()
//----------------------------------------------------------------------
//{{{
int main(int argc, char **argv){
    int i, opt;
    char *s=NULL;
    const struct codata_constant_type **ccptr;

    int year;
    char patterns[PATTERN_SIZE];
    patterns[0]='\0';
    char *pattern;
    char *tokenptr;
    int a = 0;
    int e = 0;
    
    char years_help[128];
    int nyears=0, iy;
    const enum codata_dataset *dss;

    static struct option_t loptions[]={
    {"-y", "--year" ,   "YEAR",      NULL},
    {"-p", "--pattern", "PATTERN",   "Regex pattern for filtering the constants."},
    {"-a", "--value",   NULL,        "Show only the value."},
    {"-e", "--error",   NULL,        "Show only the uncertainty."},
    {"-u", "--usage",   NULL,        "Show usage text and exit."},
    {"-v", "--version", NULL,        "Show version information and exit."},
    {"-h", "--help",   NULL,        "Show help text and exit."},
    {NULL, NULL,        NULL,        NULL} };

    /* The adjustments the library was built with, most recent first. */
    dss = codata_datasets(&nyears);
    strcpy(years_help, "Codata constants:");
    for(iy=nyears-1;iy>=0;iy--){
        char buf[16];
        sprintf(buf, " %d%s", (int)dss[iy], (iy>0) ? "," : ".");
        strcat(years_help, buf);
    }
    loptions[0].help = years_help;
    year = (int)CODATA_LATEST;

    for(i=1;i<argc;i++){
        s = long2short(argv[i], loptions);
        if(s!=NULL){argv[i]=s;}
    }

    while ((opt = getopt(argc, argv, ":y:p:aeuvh")) != -1) {
        switch (opt) {
            case 'y':
                year = atoi(optarg);
                break;
            case 'p':
                if(strlen(patterns) > 0){strcat(patterns, ";");}
                strcat(patterns, optarg);
                break;
            case 'a':
                a=1;
                break;
            case 'e':
                e=1;
                break;
            case 'v':
                version_text();
                return EXIT_SUCCESS;
                break;
            case 'u':
                usage_text(1);
                return EXIT_SUCCESS;
                break;
            case 'h':
                help_text(loptions);
                return EXIT_SUCCESS;
                break;
            case ':': 
                fprintf(stderr, "Option needs a value.\n"); 
                break; 
            case '?': 
                fprintf(stderr, "Unknown option: %c\n", opt);
                break;
        }
    }

    ccptr = codata_constants((enum codata_dataset)year);
    if(ccptr == NULL){
        fprintf(stderr, "Invalid year. See --help.\n");
        return EXIT_FAILURE;
    }
    pattern = strtok_r(patterns, ";", &tokenptr);
    if(pattern == NULL){
        print_all(ccptr, pattern, &a, &e);
        EXIT_SUCCESS;
    }
    while(pattern != NULL){
        print_all(ccptr, pattern, &a, &e);
        pattern = strtok_r(NULL, ";", &tokenptr);
    }

    return EXIT_SUCCESS;
}
//----------------------------------------------------------------------
