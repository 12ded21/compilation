/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "mini.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tac.h"

int yylex();
void yyerror(char* msg);


#line 82 "mini.y.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "mini.y.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INT = 3,                        /* INT  */
  YYSYMBOL_CHAR = 4,                       /* CHAR  */
  YYSYMBOL_EQ = 5,                         /* EQ  */
  YYSYMBOL_NE = 6,                         /* NE  */
  YYSYMBOL_LT = 7,                         /* LT  */
  YYSYMBOL_LE = 8,                         /* LE  */
  YYSYMBOL_GT = 9,                         /* GT  */
  YYSYMBOL_GE = 10,                        /* GE  */
  YYSYMBOL_UMINUS = 11,                    /* UMINUS  */
  YYSYMBOL_IF = 12,                        /* IF  */
  YYSYMBOL_ELSE = 13,                      /* ELSE  */
  YYSYMBOL_WHILE = 14,                     /* WHILE  */
  YYSYMBOL_FOR = 15,                       /* FOR  */
  YYSYMBOL_BREAK = 16,                     /* BREAK  */
  YYSYMBOL_CONTINUE = 17,                  /* CONTINUE  */
  YYSYMBOL_FUNC = 18,                      /* FUNC  */
  YYSYMBOL_INPUT = 19,                     /* INPUT  */
  YYSYMBOL_OUTPUT = 20,                    /* OUTPUT  */
  YYSYMBOL_RETURN = 21,                    /* RETURN  */
  YYSYMBOL_INTEGER = 22,                   /* INTEGER  */
  YYSYMBOL_IDENTIFIER = 23,                /* IDENTIFIER  */
  YYSYMBOL_TEXT = 24,                      /* TEXT  */
  YYSYMBOL_CHARACTER = 25,                 /* CHARACTER  */
  YYSYMBOL_STRUCT = 26,                    /* STRUCT  */
  YYSYMBOL_SWITCH = 27,                    /* SWITCH  */
  YYSYMBOL_CASE = 28,                      /* CASE  */
  YYSYMBOL_DEFAULT = 29,                   /* DEFAULT  */
  YYSYMBOL_30_ = 30,                       /* '+'  */
  YYSYMBOL_31_ = 31,                       /* '-'  */
  YYSYMBOL_32_ = 32,                       /* '*'  */
  YYSYMBOL_33_ = 33,                       /* '/'  */
  YYSYMBOL_34_ = 34,                       /* '.'  */
  YYSYMBOL_35_ = 35,                       /* '('  */
  YYSYMBOL_36_ = 36,                       /* ')'  */
  YYSYMBOL_37_ = 37,                       /* ';'  */
  YYSYMBOL_38_ = 38,                       /* ','  */
  YYSYMBOL_39_ = 39,                       /* '['  */
  YYSYMBOL_40_ = 40,                       /* ']'  */
  YYSYMBOL_41_ = 41,                       /* '{'  */
  YYSYMBOL_42_ = 42,                       /* '}'  */
  YYSYMBOL_43_ = 43,                       /* '='  */
  YYSYMBOL_44_ = 44,                       /* '&'  */
  YYSYMBOL_45_ = 45,                       /* ':'  */
  YYSYMBOL_YYACCEPT = 46,                  /* $accept  */
  YYSYMBOL_program = 47,                   /* program  */
  YYSYMBOL_external_declaration_list = 48, /* external_declaration_list  */
  YYSYMBOL_var_type = 49,                  /* var_type  */
  YYSYMBOL_external_declaration = 50,      /* external_declaration  */
  YYSYMBOL_declaration = 51,               /* declaration  */
  YYSYMBOL_variable_list = 52,             /* variable_list  */
  YYSYMBOL_dim_def_list = 53,              /* dim_def_list  */
  YYSYMBOL_function = 54,                  /* function  */
  YYSYMBOL_function_head = 55,             /* function_head  */
  YYSYMBOL_parameter_list = 56,            /* parameter_list  */
  YYSYMBOL_statement = 57,                 /* statement  */
  YYSYMBOL_block = 58,                     /* block  */
  YYSYMBOL_declaration_list = 59,          /* declaration_list  */
  YYSYMBOL_statement_list = 60,            /* statement_list  */
  YYSYMBOL_assignment_statement = 61,      /* assignment_statement  */
  YYSYMBOL_dim_exp_list = 62,              /* dim_exp_list  */
  YYSYMBOL_expression = 63,                /* expression  */
  YYSYMBOL_argument_list = 64,             /* argument_list  */
  YYSYMBOL_expression_list = 65,           /* expression_list  */
  YYSYMBOL_input_statement = 66,           /* input_statement  */
  YYSYMBOL_output_statement = 67,          /* output_statement  */
  YYSYMBOL_return_statement = 68,          /* return_statement  */
  YYSYMBOL_if_statement = 69,              /* if_statement  */
  YYSYMBOL_while_statement = 70,           /* while_statement  */
  YYSYMBOL_71_1 = 71,                      /* $@1  */
  YYSYMBOL_for_statement = 72,             /* for_statement  */
  YYSYMBOL_73_2 = 73,                      /* $@2  */
  YYSYMBOL_switch_statement = 74,          /* switch_statement  */
  YYSYMBOL_75_3 = 75,                      /* $@3  */
  YYSYMBOL_case_list = 76,                 /* case_list  */
  YYSYMBOL_case_clause = 77,               /* case_clause  */
  YYSYMBOL_bc_statement = 78,              /* bc_statement  */
  YYSYMBOL_call_statement = 79,            /* call_statement  */
  YYSYMBOL_call_expression = 80,           /* call_expression  */
  YYSYMBOL_struct_definition = 81,         /* struct_definition  */
  YYSYMBOL_struct_field_list = 82,         /* struct_field_list  */
  YYSYMBOL_struct_field = 83               /* struct_field  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  13
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   367

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  46
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  38
/* YYNRULES -- Number of rules.  */
#define YYNRULES  101
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  221

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   284


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    44,     2,
      35,    36,    32,    30,    38,    31,    34,    33,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    45,    37,
       2,    43,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    39,     2,    40,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    41,     2,    42,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    44,    44,    51,    52,    58,    59,    62,    69,    70,
      72,    79,    84,    90,    94,    98,   104,   108,   112,   120,
     124,   130,   143,   154,   159,   166,   171,   172,   173,   174,
     175,   176,   177,   178,   179,   180,   181,   189,   196,   199,
     205,   206,   212,   216,   220,   225,   229,   235,   240,   246,
     250,   254,   258,   262,   266,   270,   274,   278,   282,   286,
     290,   294,   298,   303,   307,   311,   318,   322,   331,   335,
     347,   350,   353,   354,   361,   367,   371,   377,   385,   389,
     395,   395,   406,   406,   418,   417,   426,   430,   432,   438,
     445,   449,   455,   461,   468,   474,   478,   481,   485,   489,
     493,   497
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "INT", "CHAR", "EQ",
  "NE", "LT", "LE", "GT", "GE", "UMINUS", "IF", "ELSE", "WHILE", "FOR",
  "BREAK", "CONTINUE", "FUNC", "INPUT", "OUTPUT", "RETURN", "INTEGER",
  "IDENTIFIER", "TEXT", "CHARACTER", "STRUCT", "SWITCH", "CASE", "DEFAULT",
  "'+'", "'-'", "'*'", "'/'", "'.'", "'('", "')'", "';'", "','", "'['",
  "']'", "'{'", "'}'", "'='", "'&'", "':'", "$accept", "program",
  "external_declaration_list", "var_type", "external_declaration",
  "declaration", "variable_list", "dim_def_list", "function",
  "function_head", "parameter_list", "statement", "block",
  "declaration_list", "statement_list", "assignment_statement",
  "dim_exp_list", "expression", "argument_list", "expression_list",
  "input_statement", "output_statement", "return_statement",
  "if_statement", "while_statement", "$@1", "for_statement", "$@2",
  "switch_statement", "$@3", "case_list", "case_clause", "bc_statement",
  "call_statement", "call_expression", "struct_definition",
  "struct_field_list", "struct_field", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-90)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-93)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      50,   -90,   -90,   -90,    -8,    20,    50,     3,   -90,   -90,
       1,   -90,    14,   -90,   -90,    12,   131,    94,   131,   -90,
      21,    41,    27,     7,     9,   -90,    75,   -90,    25,   131,
      67,    45,    77,    66,   -90,    25,   -90,   -90,   103,   109,
     -90,   147,   126,   -90,   -90,     2,   -90,   -90,   180,   135,
     -90,   169,   171,   172,   -90,   -90,   185,   132,   300,   -90,
      79,   -90,   188,   179,   300,   300,   300,   300,    51,   -90,
     -90,   -90,   145,   181,   279,   183,   184,   192,   -90,   -90,
     -90,   -90,   193,   200,   -90,   175,   207,   300,   300,   323,
     -90,   -90,   -90,    13,   300,   309,   300,   300,   300,    80,
      51,   300,   182,    46,   226,   182,   206,   194,   136,   -90,
     -90,   -90,   300,   300,   300,   300,   300,   300,   300,   300,
     300,   300,   223,   -90,   -90,   -90,   -90,   -90,   210,   -90,
     233,   265,    82,   216,   300,   215,   182,   238,   309,   232,
     245,    62,   309,   300,   300,   141,   272,   300,   -90,   254,
     251,   -90,   -90,    78,   120,   120,   120,   120,   120,   120,
     111,   111,   182,   182,    85,   -90,    25,   -90,   300,   255,
     253,   256,   300,   -90,    99,   309,   -90,   -90,   309,   260,
     285,   206,   271,   300,    97,   307,    25,   218,   -90,   215,
     309,   -90,   280,   -90,   284,   251,   -90,   309,   300,    25,
     -90,   323,   153,   -90,   309,   -90,   290,   305,   283,    57,
     -90,   -90,   288,   178,   -90,   -90,    25,   178,   178,   -90,
     178
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     5,     6,    22,     0,     0,     2,     0,     3,     8,
       0,     9,     0,     1,     4,     0,    25,     0,    25,    10,
       0,     0,     0,     0,     0,    96,     0,    23,     0,     0,
       0,     0,     0,     0,    95,     0,    38,    21,     0,     0,
      97,     0,     0,    94,     7,     0,    24,   100,     0,     0,
      98,     0,     0,     0,    90,    91,     0,     0,     0,    61,
      63,    62,     0,     0,     0,     0,     0,     0,     0,    39,
      40,    36,     0,     0,     0,     0,     0,     0,    31,    32,
      33,    34,     0,     0,    64,     0,     0,     0,     0,     0,
      74,    75,    76,    63,     0,    77,    70,     0,     0,    67,
       0,     0,    53,    66,     0,    65,    13,     0,     0,    37,
      41,    26,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    27,    28,    30,    35,    29,     0,    99,
       0,     0,    63,     0,    70,    67,    66,     0,    72,     0,
      71,     0,    42,     0,     0,     0,     0,     0,    60,     0,
      15,    14,    11,     0,    54,    55,    56,    57,    58,    59,
      49,    50,    51,    52,    68,   101,     0,    80,     0,     0,
      68,    93,     0,    47,     0,    44,    12,    84,    43,     0,
       0,    16,     0,     0,    69,    78,     0,     0,    93,    69,
      73,    48,     0,    19,     0,    18,    17,    45,     0,     0,
      81,     0,     0,    20,    46,    79,     0,     0,     0,     0,
      87,    82,     0,     0,    85,    86,     0,     0,    89,    83,
      88
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -90,   -90,   -90,   167,   324,   -90,   229,   155,   -90,   -90,
     316,   -71,   -28,   -90,   -76,   -86,   -89,   -56,   203,   -90,
     -90,   -90,   -90,   -90,   -90,   -90,   -90,   -90,   -90,   -90,
     -90,   129,   -90,   -90,   -90,   -90,   -90,   325
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     5,     6,     7,     8,    69,   108,   150,     9,    10,
      21,    70,    71,    45,    72,    73,    99,    74,   139,   140,
      75,    76,    77,    78,    79,   186,    80,   216,    81,   192,
     209,   210,    82,    83,    84,    11,    24,    25
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      37,   110,    95,   133,   135,     1,     2,    44,   102,   103,
     104,   105,     1,     2,    51,    12,    52,    53,    54,    55,
      13,    56,    57,    58,    59,    60,    15,    61,    62,    63,
      31,   130,   131,    64,    65,    22,    16,    66,   136,    32,
     138,   141,   142,    36,    27,   146,    67,    18,   134,    19,
      30,    33,    97,     1,     2,    17,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,    36,   112,   113,   114,
     115,   116,   117,     3,   106,   184,     4,    28,   138,    29,
     137,   189,    40,   107,    41,   207,   208,   174,   175,   147,
      39,   178,   118,   119,   120,   121,   137,     1,     2,   214,
      42,   181,   173,    43,   112,   113,   114,   115,   116,   117,
     182,    35,   187,    29,    96,   206,   190,   134,    97,   143,
      22,    97,    98,   144,    97,    98,    46,   197,   183,   118,
     119,   120,   121,   137,     1,     2,   143,   218,   185,   191,
     198,   220,   204,   120,   121,   137,    47,   110,    48,   110,
     118,   119,   120,   121,   137,    91,    92,    51,   200,    52,
      53,    54,    55,    50,    56,    57,    58,    59,    60,    49,
      61,   205,    63,   152,   153,    86,    64,    65,   176,   153,
      66,   207,   208,    20,    23,    20,    36,   109,   219,    67,
      51,    23,    52,    53,    54,    55,    38,    56,    57,    58,
      59,    60,    85,    61,    87,    63,    88,    89,    90,    64,
      65,   100,    68,    66,   101,   128,   137,   151,   111,    36,
     123,   124,    67,   112,   113,   114,   115,   116,   117,   125,
     126,   112,   113,   114,   115,   116,   117,   127,   112,   113,
     114,   115,   116,   117,   129,   149,   164,   165,   118,   119,
     120,   121,   137,   168,   143,   201,   118,   119,   120,   121,
     137,   170,   148,   118,   119,   120,   121,   137,   171,   166,
     112,   113,   114,   115,   116,   117,   179,   112,   113,   114,
     115,   116,   117,   172,   112,   113,   114,   115,   116,   117,
     180,   188,    97,   -92,   196,   118,   119,   120,   121,   137,
     193,   167,   118,   119,   120,   121,   137,   194,   177,   118,
     119,   120,   121,   122,   112,   113,   114,   115,   116,   117,
     199,   202,    59,    93,   203,    61,   211,   212,   213,   145,
      14,    64,    94,   217,    26,    66,   195,   169,   215,   118,
     119,   120,   121,   137,    67,    59,   132,     0,    61,    34,
       0,     0,     0,     0,    64,    65,     0,     0,    66,     0,
       0,     0,     0,     0,     0,     0,     0,    67
};

static const yytype_int16 yycheck[] =
{
      28,    72,    58,    89,    93,     3,     4,    35,    64,    65,
      66,    67,     3,     4,    12,    23,    14,    15,    16,    17,
       0,    19,    20,    21,    22,    23,    23,    25,    26,    27,
      23,    87,    88,    31,    32,    26,    35,    35,    94,    32,
      96,    97,    98,    41,    23,   101,    44,    35,    35,    37,
      23,    42,    39,     3,     4,    41,   112,   113,   114,   115,
     116,   117,   118,   119,   120,   121,    41,     5,     6,     7,
       8,     9,    10,    23,    23,   164,    26,    36,   134,    38,
      34,   170,    37,    32,    39,    28,    29,   143,   144,    43,
      23,   147,    30,    31,    32,    33,    34,     3,     4,    42,
      23,    23,    40,    37,     5,     6,     7,     8,     9,    10,
      32,    36,   168,    38,    35,   201,   172,    35,    39,    39,
      26,    39,    43,    43,    39,    43,    23,   183,    43,    30,
      31,    32,    33,    34,     3,     4,    39,   213,   166,    40,
      43,   217,   198,    32,    33,    34,    37,   218,    39,   220,
      30,    31,    32,    33,    34,    23,    24,    12,   186,    14,
      15,    16,    17,    37,    19,    20,    21,    22,    23,    22,
      25,   199,    27,    37,    38,    40,    31,    32,    37,    38,
      35,    28,    29,    16,    17,    18,    41,    42,   216,    44,
      12,    24,    14,    15,    16,    17,    29,    19,    20,    21,
      22,    23,    22,    25,    35,    27,    35,    35,    23,    31,
      32,    23,    45,    35,    35,    40,    34,    23,    37,    41,
      37,    37,    44,     5,     6,     7,     8,     9,    10,    37,
      37,     5,     6,     7,     8,     9,    10,    37,     5,     6,
       7,     8,     9,    10,    37,    39,    23,    37,    30,    31,
      32,    33,    34,    37,    39,    37,    30,    31,    32,    33,
      34,    23,    36,    30,    31,    32,    33,    34,    36,    36,
       5,     6,     7,     8,     9,    10,    22,     5,     6,     7,
       8,     9,    10,    38,     5,     6,     7,     8,     9,    10,
      39,    36,    39,    37,    23,    30,    31,    32,    33,    34,
      40,    36,    30,    31,    32,    33,    34,    22,    36,    30,
      31,    32,    33,    34,     5,     6,     7,     8,     9,    10,
      13,    41,    22,    23,    40,    25,    36,    22,    45,   100,
       6,    31,    32,    45,    18,    35,   181,   134,   209,    30,
      31,    32,    33,    34,    44,    22,    23,    -1,    25,    24,
      -1,    -1,    -1,    -1,    31,    32,    -1,    -1,    35,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    44
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,    23,    26,    47,    48,    49,    50,    54,
      55,    81,    23,     0,    50,    23,    35,    41,    35,    37,
      49,    56,    26,    49,    82,    83,    56,    23,    36,    38,
      23,    23,    32,    42,    83,    36,    41,    58,    49,    23,
      37,    39,    23,    37,    58,    59,    23,    37,    39,    22,
      37,    12,    14,    15,    16,    17,    19,    20,    21,    22,
      23,    25,    26,    27,    31,    32,    35,    44,    49,    51,
      57,    58,    60,    61,    63,    66,    67,    68,    69,    70,
      72,    74,    78,    79,    80,    22,    40,    35,    35,    35,
      23,    23,    24,    23,    32,    63,    35,    39,    43,    62,
      23,    35,    63,    63,    63,    63,    23,    32,    52,    42,
      57,    37,     5,     6,     7,     8,     9,    10,    30,    31,
      32,    33,    34,    37,    37,    37,    37,    37,    40,    37,
      63,    63,    23,    61,    35,    62,    63,    34,    63,    64,
      65,    63,    63,    39,    43,    52,    63,    43,    36,    39,
      53,    23,    37,    38,    63,    63,    63,    63,    63,    63,
      63,    63,    63,    63,    23,    37,    36,    36,    37,    64,
      23,    36,    38,    40,    63,    63,    37,    36,    63,    22,
      39,    23,    32,    43,    62,    58,    71,    63,    36,    62,
      63,    40,    75,    40,    22,    53,    23,    63,    43,    13,
      58,    37,    41,    40,    63,    58,    61,    28,    29,    76,
      77,    36,    22,    45,    42,    77,    73,    45,    60,    58,
      60
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    46,    47,    48,    48,    49,    49,    50,    50,    50,
      50,    51,    51,    52,    52,    52,    52,    52,    52,    53,
      53,    54,    55,    56,    56,    56,    57,    57,    57,    57,
      57,    57,    57,    57,    57,    57,    57,    58,    59,    59,
      60,    60,    61,    61,    61,    61,    61,    62,    62,    63,
      63,    63,    63,    63,    63,    63,    63,    63,    63,    63,
      63,    63,    63,    63,    63,    63,    63,    63,    63,    63,
      64,    64,    65,    65,    66,    67,    67,    68,    69,    69,
      71,    70,    73,    72,    75,    74,    76,    76,    77,    77,
      78,    78,    79,    80,    81,    82,    82,    83,    83,    83,
      83,    83
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     1,     6,     1,     1,
       3,     3,     4,     1,     2,     2,     3,     4,     4,     3,
       4,     5,     1,     2,     4,     0,     2,     2,     2,     2,
       2,     1,     1,     1,     1,     2,     1,     4,     0,     2,
       1,     2,     3,     4,     4,     5,     6,     3,     4,     3,
       3,     3,     3,     2,     3,     3,     3,     3,     3,     3,
       3,     1,     1,     1,     1,     2,     2,     2,     3,     4,
       0,     1,     1,     3,     2,     2,     2,     2,     5,     7,
       0,     6,     0,    10,     0,     8,     2,     1,     4,     3,
       1,     1,     4,     4,     6,     2,     1,     3,     4,     6,
       4,     7
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: external_declaration_list  */
#line 45 "mini.y"
{
	tac_last=(yyvsp[0].tac);
	tac_complete();
}
#line 1332 "mini.y.c"
    break;

  case 4: /* external_declaration_list: external_declaration_list external_declaration  */
#line 53 "mini.y"
{
	(yyval.tac)=join_tac((yyvsp[-1].tac), (yyvsp[0].tac));
}
#line 1340 "mini.y.c"
    break;

  case 5: /* var_type: INT  */
#line 58 "mini.y"
               { (yyval.num) = VAR_INT; }
#line 1346 "mini.y.c"
    break;

  case 6: /* var_type: CHAR  */
#line 59 "mini.y"
       { (yyval.num) = VAR_CHAR; }
#line 1352 "mini.y.c"
    break;

  case 7: /* external_declaration: var_type IDENTIFIER '(' parameter_list ')' block  */
#line 63 "mini.y"
{
	SYM *tmp_func = declare_func((yyvsp[-4].string), (yyvsp[-5].num));
	scope=0;
	TAC *body = do_func(tmp_func, (yyvsp[-2].tac), (yyvsp[0].tac));
	(yyval.tac) = body;
}
#line 1363 "mini.y.c"
    break;

  case 10: /* external_declaration: var_type IDENTIFIER ';'  */
#line 73 "mini.y"
{
	TAC *var = declare_var((yyvsp[-1].string));
	(yyval.tac) = declare_var_type(var, (yyvsp[-2].num), NULL);
}
#line 1372 "mini.y.c"
    break;

  case 11: /* declaration: var_type variable_list ';'  */
#line 80 "mini.y"
{
	/* 写一个函数，将这个 variable_list 的所有变量的值都确定下来 */
	(yyval.tac) = declare_var_type((yyvsp[-1].tac), (yyvsp[-2].num), NULL);
}
#line 1381 "mini.y.c"
    break;

  case 12: /* declaration: STRUCT IDENTIFIER variable_list ';'  */
#line 85 "mini.y"
{
	(yyval.tac)=declare_var_type((yyvsp[-1].tac), VAR_STRUCT, get_var((yyvsp[-2].string)));
}
#line 1389 "mini.y.c"
    break;

  case 13: /* variable_list: IDENTIFIER  */
#line 91 "mini.y"
{
	(yyval.tac)=declare_var((yyvsp[0].string));
}
#line 1397 "mini.y.c"
    break;

  case 14: /* variable_list: '*' IDENTIFIER  */
#line 95 "mini.y"
{
	(yyval.tac)=declare_ptr_var((yyvsp[0].string));
}
#line 1405 "mini.y.c"
    break;

  case 15: /* variable_list: IDENTIFIER dim_def_list  */
#line 99 "mini.y"
{
	TAC *tmp = declare_ptr_var((yyvsp[-1].string));  /* 按照指针进行处理 */
	set_arr(tmp->a, (yyvsp[0].int_list));  /* 设置数组维数等因素 */
	(yyval.tac) = tmp;
}
#line 1415 "mini.y.c"
    break;

  case 16: /* variable_list: variable_list ',' IDENTIFIER  */
#line 105 "mini.y"
{
	(yyval.tac)=join_tac((yyvsp[-2].tac), declare_var((yyvsp[0].string)));
}
#line 1423 "mini.y.c"
    break;

  case 17: /* variable_list: variable_list ',' '*' IDENTIFIER  */
#line 109 "mini.y"
{
	(yyval.tac)=join_tac((yyvsp[-3].tac), declare_ptr_var((yyvsp[0].string)));
}
#line 1431 "mini.y.c"
    break;

  case 18: /* variable_list: variable_list ',' IDENTIFIER dim_def_list  */
#line 113 "mini.y"
{
	TAC *tmp = declare_ptr_var((yyvsp[-1].string));  /* 按照指针进行处理 */
	set_arr(tmp->a, (yyvsp[0].int_list));  /* 设置数组维数等因素 */
	(yyval.tac) = join_tac((yyvsp[-3].tac), tmp);
}
#line 1441 "mini.y.c"
    break;

  case 19: /* dim_def_list: '[' INTEGER ']'  */
#line 121 "mini.y"
{
	(yyval.int_list) = link_dim(NULL, atoi((yyvsp[-1].string)));
}
#line 1449 "mini.y.c"
    break;

  case 20: /* dim_def_list: dim_def_list '[' INTEGER ']'  */
#line 125 "mini.y"
{
	(yyval.int_list) = link_dim((yyvsp[-3].int_list), atoi((yyvsp[-1].string)));
}
#line 1457 "mini.y.c"
    break;

  case 21: /* function: function_head '(' parameter_list ')' block  */
#line 131 "mini.y"
{
	(yyval.tac)=do_func((yyvsp[-4].sym), (yyvsp[-2].tac), (yyvsp[0].tac));
	scope=0; /* Leave local scope. */
	sym_tab_local=NULL; /* Clear local symbol table. */
}
#line 1467 "mini.y.c"
    break;

  case 22: /* function_head: IDENTIFIER  */
#line 144 "mini.y"
{
	if(strcmp((yyvsp[0].string), "main") != 0) {
		yyerror("Non-main functions must declare return type int");
	}
	(yyval.sym)=declare_func((yyvsp[0].string), -1);
	scope=1; /* Enter local scope. */
	sym_tab_local=NULL; /* Init local symbol table. */
}
#line 1480 "mini.y.c"
    break;

  case 23: /* parameter_list: var_type IDENTIFIER  */
#line 155 "mini.y"
{
	TAC *tmp_para = declare_para((yyvsp[0].string));
	(yyval.tac) = declare_var_type(tmp_para, (yyvsp[-1].num), NULL);
}
#line 1489 "mini.y.c"
    break;

  case 24: /* parameter_list: parameter_list ',' var_type IDENTIFIER  */
#line 160 "mini.y"
{
	TAC *tmp_para = declare_para((yyvsp[0].string));
	(yyval.tac) = declare_var_type(tmp_para, (yyvsp[-1].num), NULL);
	(yyval.tac)=join_tac((yyvsp[-3].tac), tmp_para);
}
#line 1499 "mini.y.c"
    break;

  case 25: /* parameter_list: %empty  */
#line 166 "mini.y"
{
	(yyval.tac)=NULL;
}
#line 1507 "mini.y.c"
    break;

  case 37: /* block: '{' declaration_list statement_list '}'  */
#line 190 "mini.y"
{
	(yyval.tac)=join_tac((yyvsp[-2].tac), (yyvsp[-1].tac));
}
#line 1515 "mini.y.c"
    break;

  case 38: /* declaration_list: %empty  */
#line 196 "mini.y"
{
	(yyval.tac)=NULL;
}
#line 1523 "mini.y.c"
    break;

  case 39: /* declaration_list: declaration_list declaration  */
#line 200 "mini.y"
{
	(yyval.tac)=join_tac((yyvsp[-1].tac), (yyvsp[0].tac));
}
#line 1531 "mini.y.c"
    break;

  case 41: /* statement_list: statement_list statement  */
#line 207 "mini.y"
{
	(yyval.tac)=join_tac((yyvsp[-1].tac), (yyvsp[0].tac));
}
#line 1539 "mini.y.c"
    break;

  case 42: /* assignment_statement: IDENTIFIER '=' expression  */
#line 213 "mini.y"
{
	(yyval.tac)=do_assign(get_var((yyvsp[-2].string)), (yyvsp[0].exp));
}
#line 1547 "mini.y.c"
    break;

  case 43: /* assignment_statement: '*' expression '=' expression  */
#line 217 "mini.y"
{
	(yyval.tac)=do_store((yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1555 "mini.y.c"
    break;

  case 44: /* assignment_statement: IDENTIFIER dim_exp_list '=' expression  */
#line 221 "mini.y"
{
	EXP *addr = arr2ptr1(get_var((yyvsp[-3].string)), (yyvsp[-2].exp));
	(yyval.tac)=do_store(addr, (yyvsp[0].exp));
}
#line 1564 "mini.y.c"
    break;

  case 45: /* assignment_statement: expression '.' IDENTIFIER '=' expression  */
#line 226 "mini.y"
{
    (yyval.tac) = do_field_store((yyvsp[-4].exp), (yyvsp[-2].string), (yyvsp[0].exp));
}
#line 1572 "mini.y.c"
    break;

  case 46: /* assignment_statement: expression '.' IDENTIFIER dim_exp_list '=' expression  */
#line 230 "mini.y"
{
	(yyval.tac) = do_field_array_store((yyvsp[-5].exp), (yyvsp[-3].string), (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1580 "mini.y.c"
    break;

  case 47: /* dim_exp_list: '[' expression ']'  */
#line 236 "mini.y"
{
	
	(yyval.exp) = link_exp_dim(NULL, (yyvsp[-1].exp));
}
#line 1589 "mini.y.c"
    break;

  case 48: /* dim_exp_list: dim_exp_list '[' expression ']'  */
#line 241 "mini.y"
{
	(yyval.exp) = link_exp_dim((yyvsp[-3].exp), (yyvsp[-1].exp));
}
#line 1597 "mini.y.c"
    break;

  case 49: /* expression: expression '+' expression  */
#line 247 "mini.y"
{
	(yyval.exp)=do_bin(TAC_ADD, (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1605 "mini.y.c"
    break;

  case 50: /* expression: expression '-' expression  */
#line 251 "mini.y"
{
	(yyval.exp)=do_bin(TAC_SUB, (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1613 "mini.y.c"
    break;

  case 51: /* expression: expression '*' expression  */
#line 255 "mini.y"
{
	(yyval.exp)=do_bin(TAC_MUL, (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1621 "mini.y.c"
    break;

  case 52: /* expression: expression '/' expression  */
#line 259 "mini.y"
{
	(yyval.exp)=do_bin(TAC_DIV, (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1629 "mini.y.c"
    break;

  case 53: /* expression: '-' expression  */
#line 263 "mini.y"
{
	(yyval.exp)=do_un(TAC_NEG, (yyvsp[0].exp));
}
#line 1637 "mini.y.c"
    break;

  case 54: /* expression: expression EQ expression  */
#line 267 "mini.y"
{
	(yyval.exp)=do_cmp(TAC_EQ, (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1645 "mini.y.c"
    break;

  case 55: /* expression: expression NE expression  */
#line 271 "mini.y"
{
	(yyval.exp)=do_cmp(TAC_NE, (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1653 "mini.y.c"
    break;

  case 56: /* expression: expression LT expression  */
#line 275 "mini.y"
{
	(yyval.exp)=do_cmp(TAC_LT, (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1661 "mini.y.c"
    break;

  case 57: /* expression: expression LE expression  */
#line 279 "mini.y"
{
	(yyval.exp)=do_cmp(TAC_LE, (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1669 "mini.y.c"
    break;

  case 58: /* expression: expression GT expression  */
#line 283 "mini.y"
{
	(yyval.exp)=do_cmp(TAC_GT, (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1677 "mini.y.c"
    break;

  case 59: /* expression: expression GE expression  */
#line 287 "mini.y"
{
	(yyval.exp)=do_cmp(TAC_GE, (yyvsp[-2].exp), (yyvsp[0].exp));
}
#line 1685 "mini.y.c"
    break;

  case 60: /* expression: '(' expression ')'  */
#line 291 "mini.y"
{
	(yyval.exp)=(yyvsp[-1].exp);
}
#line 1693 "mini.y.c"
    break;

  case 61: /* expression: INTEGER  */
#line 295 "mini.y"
{
	(yyval.exp)=mk_exp(NULL, mk_const(atoi((yyvsp[0].string))), NULL);
}
#line 1701 "mini.y.c"
    break;

  case 62: /* expression: CHARACTER  */
#line 299 "mini.y"
{
	(yyval.exp)=mk_exp(NULL, mk_const((int)(yyvsp[0].string)[1]), NULL);
	(yyval.exp)->ret->type = SYM_CHAR;
}
#line 1710 "mini.y.c"
    break;

  case 63: /* expression: IDENTIFIER  */
#line 304 "mini.y"
{
	(yyval.exp)=mk_exp(NULL, get_var((yyvsp[0].string)), NULL);
}
#line 1718 "mini.y.c"
    break;

  case 64: /* expression: call_expression  */
#line 308 "mini.y"
{
	(yyval.exp)=(yyvsp[0].exp);
}
#line 1726 "mini.y.c"
    break;

  case 65: /* expression: '&' expression  */
#line 312 "mini.y"
{
	if((yyvsp[0].exp)->ret->origin_addr_exp == NULL)
		(yyval.exp)=do_addr(TAC_ADDR, (yyvsp[0].exp));
	else
		(yyval.exp)=(yyvsp[0].exp)->ret->origin_addr_exp;
}
#line 1737 "mini.y.c"
    break;

  case 66: /* expression: '*' expression  */
#line 319 "mini.y"
{
	(yyval.exp)=do_deref(TAC_LOAD, (yyvsp[0].exp));
}
#line 1745 "mini.y.c"
    break;

  case 67: /* expression: IDENTIFIER dim_exp_list  */
#line 323 "mini.y"
{
	EXP *tmp = arr2ptr1(get_var((yyvsp[-1].string)), (yyvsp[0].exp)); /* 将数组表达式转换为指针表达式 */
	SYM *tmp_sym = get_var((yyvsp[-1].string));
	if(tmp_sym->var_type == VAR_STRUCT)
		(yyval.exp) = tmp;
	else
		(yyval.exp)=do_deref(TAC_LOAD, tmp);
}
#line 1758 "mini.y.c"
    break;

  case 68: /* expression: expression '.' IDENTIFIER  */
#line 332 "mini.y"
{
	(yyval.exp) = do_field_access((yyvsp[-2].exp), (yyvsp[0].string));
}
#line 1766 "mini.y.c"
    break;

  case 69: /* expression: expression '.' IDENTIFIER dim_exp_list  */
#line 336 "mini.y"
{
	(yyval.exp) = do_field_array_access((yyvsp[-3].exp), (yyvsp[-1].string), (yyvsp[0].exp));
}
#line 1774 "mini.y.c"
    break;

  case 70: /* argument_list: %empty  */
#line 347 "mini.y"
{
	(yyval.exp)=NULL;
}
#line 1782 "mini.y.c"
    break;

  case 73: /* expression_list: expression_list ',' expression  */
#line 355 "mini.y"
{
	(yyvsp[0].exp)->next=(yyvsp[-2].exp);
	(yyval.exp)=(yyvsp[0].exp);
}
#line 1791 "mini.y.c"
    break;

  case 74: /* input_statement: INPUT IDENTIFIER  */
#line 362 "mini.y"
{
	(yyval.tac)=do_input(get_var((yyvsp[0].string)));
}
#line 1799 "mini.y.c"
    break;

  case 75: /* output_statement: OUTPUT IDENTIFIER  */
#line 368 "mini.y"
{
	(yyval.tac)=do_output(get_var((yyvsp[0].string)));
}
#line 1807 "mini.y.c"
    break;

  case 76: /* output_statement: OUTPUT TEXT  */
#line 372 "mini.y"
{
	(yyval.tac)=do_output(mk_text((yyvsp[0].string)));
}
#line 1815 "mini.y.c"
    break;

  case 77: /* return_statement: RETURN expression  */
#line 378 "mini.y"
{
	TAC *t=mk_tac(TAC_RETURN, (yyvsp[0].exp)->ret, NULL, NULL);
	t->prev=(yyvsp[0].exp)->tac;
	(yyval.tac)=t;
}
#line 1825 "mini.y.c"
    break;

  case 78: /* if_statement: IF '(' expression ')' block  */
#line 386 "mini.y"
{
	(yyval.tac)=do_if((yyvsp[-2].exp), (yyvsp[0].tac));
}
#line 1833 "mini.y.c"
    break;

  case 79: /* if_statement: IF '(' expression ')' block ELSE block  */
#line 390 "mini.y"
{
	(yyval.tac)=do_test((yyvsp[-4].exp), (yyvsp[-2].tac), (yyvsp[0].tac));
}
#line 1841 "mini.y.c"
    break;

  case 80: /* $@1: %empty  */
#line 395 "mini.y"
                                           {
	push_label(&continue_stack, next_label++);
	push_label(&break_stack, next_label++);
}
#line 1850 "mini.y.c"
    break;

  case 81: /* while_statement: WHILE '(' expression ')' $@1 block  */
#line 399 "mini.y"
{
	(yyval.tac)=do_while((yyvsp[-3].exp), (yyvsp[0].tac));
	pop_label(&continue_stack);
	pop_label(&break_stack);
}
#line 1860 "mini.y.c"
    break;

  case 82: /* $@2: %empty  */
#line 406 "mini.y"
                                                                                         {
	push_label(&continue_stack, next_label++);
	push_label(&break_stack, next_label++);
}
#line 1869 "mini.y.c"
    break;

  case 83: /* for_statement: FOR '(' assignment_statement ';' expression ';' assignment_statement ')' $@2 block  */
#line 410 "mini.y"
{
	(yyval.tac)=do_for((yyvsp[-7].tac), (yyvsp[-5].exp), (yyvsp[-3].tac), (yyvsp[0].tac));
	pop_label(&continue_stack);
	pop_label(&break_stack);
}
#line 1879 "mini.y.c"
    break;

  case 84: /* $@3: %empty  */
#line 418 "mini.y"
{
	push_label(&break_stack, next_label++);
}
#line 1887 "mini.y.c"
    break;

  case 85: /* switch_statement: SWITCH '(' expression ')' $@3 '{' case_list '}'  */
#line 421 "mini.y"
{	
	(yyval.tac) = do_switch((yyvsp[-5].exp),(yyvsp[-1].tac));
	pop_label(&break_stack);
}
#line 1896 "mini.y.c"
    break;

  case 86: /* case_list: case_list case_clause  */
#line 427 "mini.y"
{
	(yyval.tac) = join_tac((yyvsp[-1].tac), (yyvsp[0].tac));
}
#line 1904 "mini.y.c"
    break;

  case 88: /* case_clause: CASE INTEGER ':' statement_list  */
#line 433 "mini.y"
{
	TAC *t = mk_tac(TAC_CASE, mk_const(atoi((yyvsp[-2].string))), NULL, NULL);
	t->case_body = (yyvsp[0].tac); /* store body */
	(yyval.tac) = t;
}
#line 1914 "mini.y.c"
    break;

  case 89: /* case_clause: DEFAULT ':' statement_list  */
#line 439 "mini.y"
{
	TAC *t = mk_tac(TAC_DEFAULT, NULL, NULL, NULL);
	t->case_body = (yyvsp[0].tac);
	(yyval.tac) = t;
}
#line 1924 "mini.y.c"
    break;

  case 90: /* bc_statement: BREAK  */
#line 446 "mini.y"
{
	(yyval.tac)=do_break();
}
#line 1932 "mini.y.c"
    break;

  case 91: /* bc_statement: CONTINUE  */
#line 450 "mini.y"
{
	(yyval.tac)=do_continue();
}
#line 1940 "mini.y.c"
    break;

  case 92: /* call_statement: IDENTIFIER '(' argument_list ')'  */
#line 456 "mini.y"
{
	(yyval.tac)=do_call((yyvsp[-3].string), (yyvsp[-1].exp));
}
#line 1948 "mini.y.c"
    break;

  case 93: /* call_expression: IDENTIFIER '(' argument_list ')'  */
#line 462 "mini.y"
{
	(yyval.exp)=do_call_ret((yyvsp[-3].string), (yyvsp[-1].exp));
}
#line 1956 "mini.y.c"
    break;

  case 94: /* struct_definition: STRUCT IDENTIFIER '{' struct_field_list '}' ';'  */
#line 469 "mini.y"
{
    (yyval.tac) = declare_struct((yyvsp[-4].string), (yyvsp[-2].sym)); /* $4 表示字段的临时链表，由下面的 struct_field_list 构造 */
}
#line 1964 "mini.y.c"
    break;

  case 95: /* struct_field_list: struct_field_list struct_field  */
#line 475 "mini.y"
{ 
	(yyval.sym) = join_field_list((yyvsp[-1].sym), (yyvsp[0].sym)); 
}
#line 1972 "mini.y.c"
    break;

  case 97: /* struct_field: var_type IDENTIFIER ';'  */
#line 482 "mini.y"
{
    (yyval.sym) = mk_field_sym((yyvsp[-1].string), (yyvsp[-2].num)); /* mk_field_sym 不会插入全局符表 */
}
#line 1980 "mini.y.c"
    break;

  case 98: /* struct_field: var_type '*' IDENTIFIER ';'  */
#line 486 "mini.y"
{
	(yyval.sym) = mk_field_ptr_sym((yyvsp[-1].string), (yyvsp[-3].num)); /* mk_field_ptr_sym 不会插入全局符表 */
}
#line 1988 "mini.y.c"
    break;

  case 99: /* struct_field: var_type IDENTIFIER '[' INTEGER ']' ';'  */
#line 490 "mini.y"
{
	(yyval.sym) = mk_field_array_sym((yyvsp[-4].string), (yyvsp[-5].num), atoi((yyvsp[-2].string))); /* mk_field_array_sym 不会插入全局符表 */	
}
#line 1996 "mini.y.c"
    break;

  case 100: /* struct_field: STRUCT IDENTIFIER IDENTIFIER ';'  */
#line 494 "mini.y"
{
	(yyval.sym) = mk_field_struct_sym((yyvsp[-1].string), get_var((yyvsp[-2].string))); /* mk_field_struct_sym 不会插入全局符表 */
}
#line 2004 "mini.y.c"
    break;

  case 101: /* struct_field: STRUCT IDENTIFIER IDENTIFIER '[' INTEGER ']' ';'  */
#line 498 "mini.y"
{
	(yyval.sym) = mk_field_struct_array_sym((yyvsp[-4].string), get_var((yyvsp[-5].string)), atoi((yyvsp[-2].string))); /* mk_field_struct_array_sym 不会插入全局符表 */
}
#line 2012 "mini.y.c"
    break;


#line 2016 "mini.y.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 504 "mini.y"


void yyerror(char* msg) 
{
	fprintf(stderr, "%s: line %d\n", msg, yylineno);
	exit(0);
}
