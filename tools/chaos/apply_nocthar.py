#!/usr/bin/env python3
"""Install the original Nocthar add-on into an existing Chaos V3 source checkout.
Run with --check first. No ROM or third-party game assets are included.
"""
import argparse, base64, json, re
from pathlib import Path
import struct, zlib

SPECIES = [
    ("LUNIMP", "Lunimp", (55,75,40,30,40,70), "STRONG_JAW", "Mind Cub", 4, 125, 64, "A quiet cub that hears thoughts.\nIts crescent glows near its chosen\ncompanion.", "VEY LUP".replace(" ",""),16),
    ("VEYLUP", "Veylup", (75,100,55,45,55,90), "STRONG_JAW", "Awakened", 11, 370, 142, "Its claws respond to fear and courage.\nIt learns to steady its thoughts\nbefore striking.", "NOCTHAR",36),
    ("NOCTHAR", "Nocthar", (85,135,95,55,90,100), "STRONG_JAW", "Lunar Wolf", 19, 950, 240, "It channels thought through its claws.\nA bond with its companion tempers\nits immense strength.", None,0),
    ("NOCTHAR_MEGA", "Nocthar", (85,180,75,65,80,175), "TOUGH_CLAWS", "Moonlit", 19, 760, 240, "Its silver fur marks a perfect bond.\nIt moves faster than its shadow\nand strikes with focused intent.", None,0),
]
# Embedded original assets are appended below.
ASSETS = {
  "graphics/pokemon/nocthar_line/lunimp/front.png": "iVBORw0KGgoAAAANSUhEUgAAAEAAAABABAMAAABYR2ztAAAAMFBMVEUA/wAIACEhIToxCGM6MUpSIXtaSnNzMaWMQr2Me5ycMd6tnLXFWu/FtcXmnPfv1u9KOOHNAAAAEHRSTlMA////////////////////wFCLQwAAAfdJREFUeJztlDFr20AYhr/LL9B3OVLLJpC7itJkKXQq3SRep8SeUgKFblm8ZSgUCt0MHoo3QSkIo8HFAXN0cSmBEPIHsimULub+Qn9CaeWkHXTnsZvfRUL38L767rvviDbaaKP/KBH9feE1gL5/tqdhgO++c/s8DQNtW2eIg3l2Gk64ORgS0YNzmDwMzLrTPwYWUIsg0BphyNwaId0PA22A7fADoI6qsAO0fZuOkJr9MCBTnACANJM1AAN3QLkXBuSsdwKk2aMyCgKMWW8GIBtUe8F2iHvAlBWR2PYJAWsTAEdFnfBw6uUINZ5DSyCPBDNb5QFPgfS1gmESrfFn2+y50L+A7S8KeMckMLa2kSGGN8Dzn/VOGCLVnVnZsNjJAB1ff0MaESm89DLkQrla32trCfS8n3Blvf6J/wHNQnc7lXM5G8NMKkH3WRNg5xzHuUlevGGTIGuWQcTMRVkBeH9skJm5v5fFZXmt6kLnxpjH/nSIyaV7opAAPWnMq0C7Fs4xIFMcHptkkHnAFi8rA2gNTGUSGC9h1FedrAAwB46VMFpq9JnrnvvLRHGWCp70ZSTU4UXAgItBRLG73dEkiisfEIOrj9FWx1WDUxKx88dvd7nMSbgVwOXSH574x1JTpywrjkj2AwDXlXXOzqrVLcXr7inm5kmj3+0GnHTucZepAAAAAElFTkSuQmCC",
  "graphics/pokemon/nocthar_line/lunimp/back.png": "iVBORw0KGgoAAAANSUhEUgAAAEAAAABABAMAAABYR2ztAAAAMFBMVEUA/wAIACEhIToxCGM6MUpSIXtaSnNzMaWMQr2Me5ycMd6tnLXFWu/FtcXmnPfv1u9KOOHNAAAAEHRSTlMA////////////////////wFCLQwAAAY5JREFUeJzt0rFqwzAQBuA7P0HOuJAoBGphAh2ydepmc0PS0qFD975AXqCP0C2hi4cOoQ4O2jKXPoQhFELRuxTJcRssuR275J+M9dmnOwnglFNO+f8gNQ89P+hvDkKs/EAoFdofqC7Aj68EgKJ88teImKfrHqDi607A0zsSBU+7QUqlYOZuEKqUfwMp/wESLrgb0DdIveuA3MQD7Pij7ADcCnhl3pGs1zMHoFgR9SCImhJtgWqlyp7ZZZ2bNhBKFTH8gLcWCIRam40F4Tg367OFU6EoTGcotdaaOXe3kNStD5+NuFi6oJ4NEvNE6ypqr9PaDofsJve6Om+DlQExXdoOdlo7FTYGZE2To10bBMIcYSaTGowraKdfShN7YZjTrQOwn0kpYwsS9yAA4OxeSkn2TkactpuwI5QxyZiZKfJfJ6RQSkqYKfSWAMBMEpiv8dY5CZtBHgPMPwhwrhcegbM8BHzRFcBQ6wcPyPMF4MRMeab37qQMWAKM9GcF+K63bqNIRAAD87F59EziiB3lC9vqhx2w15xRAAAAAElFTkSuQmCC",
  "graphics/pokemon/nocthar_line/lunimp/normal.pal": "SkFTQy1QQUwKMDEwMAoxNgowIDI1NSAwCjggMCAzMwozMyAzMyA1OAo0OSA4IDk5CjU4IDQ5IDc0CjgyIDMzIDEyMwo5MCA3NCAxMTUKMTE1IDQ5IDE2NQoxNDAgNjYgMTg5CjE0MCAxMjMgMTU2CjE1NiA0OSAyMjIKMTczIDE1NiAxODEKMTk3IDkwIDIzOQoxOTcgMTgxIDE5NwoyMzAgMTU2IDI0NwoyMzkgMjE0IDIzOQo=",
  "graphics/pokemon/nocthar_line/lunimp/shiny.pal": "SkFTQy1QQUwKMDEwMAoxNgowIDI1NSAwCjggMjUgMzMKMzMgMzMgNTgKMzMgODIgOTAKNTggNDkgNzQKNDkgMTA3IDExNQo1OCA5OSAxMDcKNzQgMTQwIDE1Ngo5MCAxNjUgMTgxCjE0MCAxMjMgMTU2Cjk5IDE4OSAyMTQKMTczIDE1NiAxODEKMTMyIDIwNiAyMzAKMTk3IDE4MSAxOTcKMTQ4IDIxNCAyMzkKMjM5IDIxNCAyMzkK",
  "graphics/pokemon/nocthar_line/veylup/front.png": "iVBORw0KGgoAAAANSUhEUgAAAEAAAABABAMAAABYR2ztAAAAMFBMVEUA/wAIACEhGTExEFIxMUJKKWtjMZRrWnt7MbWUMdaMe5yUSs6tnLXFtcXWxdbv3vetLdQWAAAAEHRSTlMA////////////////////wFCLQwAAAmtJREFUeJztlEFLG0EUx+flE+ysYxuDmzrTUVrQQ3uy0Mub/o0GqlAJBY8eCj22UChIU/DmVRqkexQ8LRropdBjSk+ihYhQKKxgsZdCcuoHKBvRmuzEL9DOZXf2/fj/37x984T4v/7NRVIIGVwD3A6EXL8GoNlgZOv+8HhwY2t0HcMFKBjjZ2Ujhyah+Z1TTR3H76UfKHKDuXm3hiFxUbRQaFrwEAsqWobqWjMZL3uRwggY0x1lLOJNH1FwAC+egi2wsO6zmAPw9TOgQy19edJHOHAIsHnuzYFi1ADOmIrPQRRGK793EUJCmimvRPgoSo8t1MIme3MQtp6mGlzFSujP4XGatsJFXa1V/bWk+oEsJTM/EMcshaB7OSLaprVm88xWG41M4ZNHhvb2uqcMwAkhxjY9J3170jllDXBAcizOSxRksyudUYAUxQcr+XKR3j1LYEJYiNGNpzkPCo3Wu84EBAiq4MNAXKssljh3DgADFrQDo4WYhmOCy4DV/oKXXve6NQSbwLJQwGqfB32JXHY5LQC2TLm+olYnFFSshVDnTQF3p1+hzUIUa9BGgXfagLMb/ZWakEI30APMcdsYN7WaK9Qk4IxWiL6nFmbuyWCtCYAxgUWUptKgYgYFCoDLOgFpmgYFT9sRTO+jPEzrrVw0Wwous5Xf0pm2FyCAeyeu65b/iuv5tRcZMC5Lr/wSSTKRDatIz7/0AqVkO3sERGs7E564TJIL69JBPgmSb/a3LzY3D3IHpfGfD/eDv8ChGgDK5ejXpYOI6kdHA4CSh1pf7paWu0u5f3W1+GV5Ur5u7AsKbvmHwBXk8u0P3bil2qonoFcAAAAASUVORK5CYII=",
  "graphics/pokemon/nocthar_line/veylup/back.png": "iVBORw0KGgoAAAANSUhEUgAAAEAAAABABAMAAABYR2ztAAAAMFBMVEUA/wAIACEhGTExEFIxMUJKKWtjMZRrWnt7MbWUMdaMe5yUSs6tnLXFtcXWxdbv3vetLdQWAAAAEHRSTlMA////////////////////wFCLQwAAAipJREFUeJztlL+KFEEQxqtWQQSDqd5evVk8uG4aUVHwwOSy6+FTnJMNDgz8Ewm6D2BuooucGI3MyU3mmSwMJheaeWAkmxyY3huIz6Az7p7sTs/6AFrJDF2//r6arq4h+h//dnD0F+DUyxuyZHtRHPSy3hKRLtL8zuoSgDXuYvVDW1ruv3rsgMFhiwQXxfCpcX5wFAa4exMQQPe/tRUhvW0AOmkD+MEevIIHWizeFIADEt0CxFmeXMoBDawFBVQsUgBWBsfhz2Dt4hzOy9bx9yAQj+JPcNCQ5/tBgXdJ9rYHf7vwHKwhhsnMDlSKW+EK1tWVXPLEpaNHYYAkNvHIIC3yloNUZ1XsNfTwXgsQsV0xDgo+ZCARkTKxAkzwILsZEVsjQGI0mre2U+wSKRtpwCod6Ob5Yo3JGjoNGNJoVMFxIQcVUJVAbBuEvE43IlKGHSp/aZjILvKIlNUadYr1lzmAN0bVescKEuBFRKQnc/3kvN7I3lX3Mc2Ixx+PGoCqpqoCsBfx/moTQFUavAPSbY54HhhiGlrULzQjOvd57itWTgDDqOtZGPD1J3U68WJIamChG5ddDXil6kNotkJ2Kgkv1hCRRrKYJxIHGElsJeCCg2dE2FmpBUIXqop+WWcetkwu0dVx9Jsz4TyX+3PPRlwrN6dWX8Me/XK6fmZyGHaYATyZPAto9MuxnABJ8wfCZTmT6Fyc/Li+GQK2pttELsj7BiAi8kc3mr3+BGw6jwg05pPUAAAAAElFTkSuQmCC",
  "graphics/pokemon/nocthar_line/veylup/normal.pal": "SkFTQy1QQUwKMDEwMAoxNgowIDI1NSAwCjggMCAzMwozMyAyNSA0OQo0OSAxNiA4Mgo0OSA0OSA2Ngo3NCA0MSAxMDcKOTkgNDkgMTQ4CjEwNyA5MCAxMjMKMTIzIDQ5IDE4MQoxNDggNDkgMjE0CjE0MCAxMjMgMTU2CjE0OCA3NCAyMDYKMTczIDE1NiAxODEKMTk3IDE4MSAxOTcKMjE0IDE5NyAyMTQKMjM5IDIyMiAyNDcK",
  "graphics/pokemon/nocthar_line/veylup/shiny.pal": "SkFTQy1QQUwKMDEwMAoxNgowIDI1NSAwCjggMjUgMzMKMjUgNDEgNDkKMzMgNzQgNzQKNDkgNDkgNjYKNDkgOTAgOTkKNjYgMTIzIDE0MAoxMDcgOTAgMTIzCjgyIDE1NiAxNzMKOTkgMTgxIDIwNgoxNDAgMTIzIDE1Ngo5OSAxODEgMTk3CjE3MyAxNTYgMTgxCjE5NyAxODEgMTk3CjIxNCAxOTcgMjE0CjIzOSAyMjIgMjQ3Cg==",
  "graphics/pokemon/nocthar_line/nocthar/front.png": "iVBORw0KGgoAAAANSUhEUgAAAEAAAABABAMAAABYR2ztAAAAMFBMVEUA/wAIABkQCCkhITExMUJKKWtjUnOlOmtzMa2Ec5ScMd6UhKWtnLXOvc7ezt737/dMEMs6AAAAEHRSTlMA////////////////////wFCLQwAABBpJREFUeJzdlW9r20Ycx0/q2GPfSfHmODa25JRtjs3kUwd7UJikbyBzxqBt+iSjsIwyCFtfxEYKJc/ShYExedBMhaBnSUOhXPwgXZ41HsgZgdGeIaEdDGoP9grGKVliJyEvYPdAh/T76L6/vxIh/8OlpS630w8Kl1gZsdaQIoQVL7aXbrIoACuO9T670K5HLEQ2qPZk/PWFwGh4G1dXPNl9S6lVPK+iRYA3L/0XotWT3V7tHPBRCM9d2ftQCNnty/icG9pa5OJzaTNna1eI9atnzYyO/wKAmigySlsyLhAymBGtIiUA2OoSTEgpY9uig8DbZVcRgQsgLVpSym4/HtTIM1qRv/MiEBTdZ0JIdciQE5aVe7UJE4BPqbXblnL/TNneq7wU8IGaCWSVBh22a+L6Q1pK/JyMPNHubltnAGufNuZw13FnUA+zygk2DMi5WuMJ2h5C1MOM2JKyP9wa1ODz7etthuh2FNayKtTOUL7fMXhTtt8YmI2iBc8ri3i6NxSHxssq9pKLKFwD/PJvReoNAyrDHRVpsm60guEwdJ5ry70YsJKC4PZEPAwQ9ulXsuMDdhFACVPW+plUGo4vYwu+zRmCEnCfbQ+HaXN2b5tjM+CfeNQFfrxVKQxkQntg8PFvdoRAwDONJRcLeH9s+7QzC6MLNe40TLED7sw3RQkhJr+IzZP3f5gFN3i6IZ643Gk++5mhDq8Zt/7zc3QkAuc1zWggQE0I00V9AZldeezEldlFIOAOcacBWMWfvtzDgxBuSx6foK8pO08RR3UU7tu9DhDC25LWEXFtBuDUIlcMV+Wo/ugvWgpuwd9qpRMNzVSdSAgZgZ3U4vEcYfcMeOJYo/oa8FOEjIQowgMQFYnWtYGyOPIytxfAJ0SfBTzXAWYij2jS4G72CNB7lPkHhIyHQGA4LmajIJU/HOuWylu/KuDdQ5vnXhbIYgQEjl1CPUIqV87HQXbluVKo3DBqlQ7RowWAc2oqwKKietARIvEx9/ypoR8S8zEA7mQYEKHWWOpXD8RRwat0t6AdEnNBZauQeQhVh/T3+3fKXjoB8rVXKcKIqeyUaI1kQFG1sqK9l0jonTG1mwhqlBCtOZf0pDcthGh3kkTGutqZy7lDCMkkR2AqI4TY+iM5ghGa9D3nnKaI1lgHXGBVCCGOGkI/7krOVcm1+YZV5MDqC0VsDM2OqQBiN0WDBVNRVnhlMdTZ3mICaNNieYkjssTGze/WB4HRMOBKU2tuMAP1VXaX0EEJP0JgHGlRwoBHBa1ATr8iOp0NwU+mTQcmVSVPHni5Ugk4nXcNcAenX9vs514jcE4ncYf/Ewx8x+ynne6fcE/nuRpX/64cfHxyn75Gv7WsgTfyB/n+RPeSP5y+rL8x8pcAWoFQol/+Ez0u0b+8IYzfNgc0OgAAAABJRU5ErkJggg==",
  "graphics/pokemon/nocthar_line/nocthar/back.png": "iVBORw0KGgoAAAANSUhEUgAAAEAAAABABAMAAABYR2ztAAAAMFBMVEUA/wAIABkQCCkhITExMUJKKWtjUnOlOmtzMa2Ec5ScMd6UhKWtnLXOvc7ezt737/dMEMs6AAAAEHRSTlMA////////////////////wFCLQwAAA5VJREFUeJzdlUFv3EQUx8cuH8Bjuxy62mjtXVWIdgv2840Ltv+pIudCUA8IiUMK4gL9EC2phHrk0AsCKdVWWvmWzXKIJnug9IKSHIJELpsXqRLiAtsDnwDN2Jt406y4M9LK0r6f//Pef94bC/H/XNZ/AfbHQjjLgtKx3bfWNoRcBvRPZH/D/9aJlsrPmJnwKFm6R5uZGau9dIlAl24ptT+Gn10VDmSbZzzdJYKPq/awz7Q+T30gQ3aVHbd0/HD/BQCkV1Ua31SHhy8BF0B2/GY8nDCf7urXkePuZcANQr2Blif9yy9n2TMJnn5O5GuF+G7ncgkrXK0THZeI3rAqak34TDH/gQQR8GTjkkT4gJkPjpiTLuAXQLmYxDUdP1XMP4ZA2tPAswUgmDEf/a2UcpMcGYrnq+U3TQn7AU+fsjpi5SGDj6Isy4VCw1ng9nnC058SBGkPKMvBAhAEFE2YWY2Qxxm6xs2FLC2K9EGOxohTHykhTxaNCJBqYGec9TIg94HUWwB89HnK03ScanVt93ChqSygz30+yMbdOVBsN3O4AfR/O+I96vV0egYYuA0BDUjmEYVGIDJAb/s8Xg6RyzbzJmVGwLGA4jmKhzXw7mAAoj6zS5WAsBKgBJ51agHcA9EKn4RJJSBEL0cxwJNHcyAhihM+pkTHQ0eILjS7VgH2EETkWHw/gs4BUgiPzG7bH5kaB8gpFtaRF0NXiU8eCiFJI592KiDvUiRE34uNj1gtu0KE0ktQGC9ubGWb3UgIv0ueHgmgGHYqe2GsoEHMMv5QuGRGSmuUaROwQXf4fseiADVQ6Ia0PT2i1VHK68zHrjmndeNFMXDEtV98VE1h+8w/MPOXX78EvpKmvmEg2j+HuW8m9L16pvj0C9zb84zfa5loO/bZHQ3Yb09q4BDr6ztSuIELZMJzLG6/0gr9Oj4dryv1ne5xSpAKSyS/r2zqanRQ7fNUrSulHNN/MHdUO2P9uMmnar6+39FjXJdnZ9YLvUP7r9Y8PlK9yp96Juz3TQruwRwInjoVEDUbVlpVtKVGVlA5XCzc1c5tpWRLbbb2OlblG4rtJiBao479axjvzmXty7dHqyOskKLzMbASFEETkEJYj02r1ssDhk0JR4jVrTy++KOrj3OhEOs6KL5Q9RMgjF41gHALRB84DSCbffa6IfEOcqLb57dzQEl69ufKPxdAIKV0Lz51lpRSvpZLP301Ve/wL4kUjkxx1lRFAAAAAElFTkSuQmCC",
  "graphics/pokemon/nocthar_line/nocthar/normal.pal": "SkFTQy1QQUwKMDEwMAoxNgowIDI1NSAwCjggMCAyNQoxNiA4IDQxCjMzIDMzIDQ5CjQ5IDQ5IDY2Cjc0IDQxIDEwNwo5OSA4MiAxMTUKMTY1IDU4IDEwNwoxMTUgNDkgMTczCjEzMiAxMTUgMTQ4CjE1NiA0OSAyMjIKMTQ4IDEzMiAxNjUKMTczIDE1NiAxODEKMjA2IDE4OSAyMDYKMjIyIDIwNiAyMjIKMjQ3IDIzOSAyNDcK",
  "graphics/pokemon/nocthar_line/nocthar/shiny.pal": "SkFTQy1QQUwKMDEwMAoxNgowIDI1NSAwCjggMjUgMjUKOCAzMyA0MQozMyAzMyA0OQo0OSA0OSA2Ngo0OSA5MCA5OQo2NiA5OSAxMDcKMTA3IDkwIDk5Cjc0IDE0OCAxNjUKMTMyIDExNSAxNDgKOTkgMTg5IDIxNAoxNDggMTMyIDE2NQoxNzMgMTU2IDE4MQoyMDYgMTg5IDIwNgoyMjIgMjA2IDIyMgoyNDcgMjM5IDI0Nwo=",
  "graphics/pokemon/nocthar_line/nocthar_mega/front.png": "iVBORw0KGgoAAAANSUhEUgAAAEAAAABABAMAAABYR2ztAAAAMFBMVEUA/wAIACEZCDEpCEpCGWNaOnOUMbWEa5ytWrWchK21Ss6tlL3ea97Frc7m1ubv3u8zGBCkAAAAEHRSTlMA////////////////////wFCLQwAAA6NJREFUeJztVF9oW2UUP7m3vt8ExgxiublpGBfbmyy3hZXFtNCqiC5qXZEKHWxCwId1rAqSBxXUvfiWrKV8hF7BxwnOufpQxzLoNgclUiwD3cquJGkt7SW/azP0ocPMfbf35k/b9dEnz0P4bs7v+51zfuecj+h/+69NkA/2h04QhfxPB/lSNaETI08niGLExNoRJa7sSyKJb0CDrWvA8r735WdQBa4CVu7NfQv4TkMBqGN+OhDW9cG9CVz8/WESqDIT3O4OD+8CpCbtgSQ2WB2urbYjhHphbilpMe5aGX3lowwrVOdiLYBwvfJ6QZt379v66Kg+/uC9Ng2m7pgqY9fcAC8RdQwvtkSJVr5MlU9ggzHG8pyjl4iG3m0Gia5+82mtDrZjBlDhPv3zBiDy42V7FCuI9zPg1wwz4Kj1dgOQvBS1+8bNyqmFjAGs6/H+qXYZfn65Dmu8nsKEwgOs7lFy4SfY09dXTtmXt4NcjPjuTrxv1LE+Noftb3F6zDBRjRGJLUIFENIslU09XgTuH2Ibn+AqUTIm6B6ms9SbvOLvY6klmJufsVn9eo1E6APYchG+P59dkklgSZTNzXtBthwfl6MWb+xDl0ISO2USMgMoGTDPZPKyIGs7ove5iENlIvJrKDEgPTKWow4DgPXhNdsdUGclxC5ssQKs9NEwiaiagB0OSW3lGutBZiGdPqMcKTidrcptgCcjPRLO4O+zSK/1w2IMKLcRAPhFyRT+KGBzojbPGwu0LEmHBuuC5As6A3HWVvMPfsiwVtV7UJ2JkBBgxlfAJbzD8vf0/tlmjAiQlcgXnFHZRWAbJZXNLpN6w5P7LROPJKIAY1k1B2xOlIUQW44JH3tCGMD3RD6e2mREg3XOlkiZlUhwGaJwEj7MU5857wcm+Kc6SOQwCF0V+zFk8qkcEBoUk4DdRSR4gJ5HGgYgkcD9AaciYE1yvbyCv45Xjm/FSHiVTfed5wNwA0Ct8ZSIRX3xgyJ/fULOYkhEvc6aeyKIC72LXUVnFfwckCUS1X/yQHnQAyS+Fos79YT8L7AcD6Ior5m220shlhgSE55kvrGse3gRjXHpjlF3o29B5h5FlLz/RLllDxQnBr9oNrrNR65xjjh1cEs1KZpz4Xsu0wD0tA2Ma4dzKjvqnp/fNXMOwRfdt7LeR9JYxx7A5J2TV7zUb5288FtsF0BQmo+5WEzcTtzck0QLuJi4fewggLgg3Bw6kEEmnZQDABzz5OdfGKfgQhj43YQAAAAASUVORK5CYII=",
  "graphics/pokemon/nocthar_line/nocthar_mega/back.png": "iVBORw0KGgoAAAANSUhEUgAAAEAAAABABAMAAABYR2ztAAAAMFBMVEUA/wAIACEZCDEpCEpCGWNaOnOUMbWEa5ytWrWchK21Ss6tlL3ea97Frc7m1ubv3u8zGBCkAAAAEHRSTlMA////////////////////wFCLQwAAA3FJREFUeJztlM9rG1cQx0dvZUJvjqEHkxI2awdqEhTRlRvaBtlIS00wdg3uJZSqh5Qlh1ZtsaH4EB36B7R0HSOmizc0aXvoIYE2FyEqqHLpwae0xZhimyiKxSL0FST9QVtYl/ckWbtSfe6l7yCe9vvZme/OzHtE/6//dJlLxylaNpWdJpp5eiwxAjRWUnGsUvwYYt4FDs29dkab/RfVsizrsusB82imhgHL2kMANPkm/kQ79XRIPwQgCfibAOqPBvSFbcsqcyABSdTrQSqixy3rxIer1pxbUYRXt2AOmYhnVRa5+Nd64Azqr7+mtL/ZBfx7qNQGTar0QYmZ2QMvYsCllgPwS1npzLyWQzSCNhM0y8wcAIopAlcjwEW4zBtXAsDlfYCLHpYjgLduWpZ0KQ2gtPySh4ej4QyPZmlkrqf7q7nfuAI9DCSJskovyt/FPIzNQgQgokX4vME5GeCTr1GbGqyDtp6+kVrbQPvmvTdwkK/F9EGAlukEv4XG9VfzwN1omUxzYnqJkjS1kmulfrJRQcRhPC2L3DAontEa02+/eQ1OFLjYbaEpx9q28++1nMMwoKFZLilikrK2beNj30mEgQUzBaC1C8Cw7Xf30WD9NJ70A5xdkTp8Ll4/sPOAX3ToAhAqdEJNGRfT+1/lm9/t8AdJrY1Qt5XeYp5pHtwF6vwskRjn/nfE1ZiW2MT2X3KoXkjKh2cZT7qEADbR5m9NeAcS7bjTxiq9JGn4Bew4S2m/cAdNHIU+19sttm7gcVOnBFfuYG3zyN088KBTpp25tvMNiUJxD401OfPqxVhxf7elKwvrad/UKYYNICPnFavK++VE7XcJTP6h57YzRML/DNCn5KFQOUZuTd6+dF9WwRnJyUMW86Xt2CkZQhZR+/zlL16UwAVdNN8nEomO/9g5Zk+l1rUvtapMMSt8nc5I/aEqi3GFVRtGxW0FnCTxsywWUFbuBXMHIHFLSEAn4UjAMcaoC3zaLbEukp3NLAnUe3fWOLvdRgsS3Wc6ncZcdy+Yhy4O1a9eb6eOAoSXhse9rcHug2EgERqfcXd38EjRRHi+YqcqNWPAQVAIX1jPVNAeiwDnF656l5J9QyVUz4cJsZXZeuWdj/pA+cet+z+EPkVUJ6pnnqv2/xvG89+fDAOj2iiJPqA+NuJRVXTA+NH6B1Uk/2WaumYTAAAAAElFTkSuQmCC",
  "graphics/pokemon/nocthar_line/nocthar_mega/normal.pal": "SkFTQy1QQUwKMDEwMAoxNgowIDI1NSAwCjggMCAzMwoyNSA4IDQ5CjQxIDggNzQKNjYgMjUgOTkKOTAgNTggMTE1CjE0OCA0OSAxODEKMTMyIDEwNyAxNTYKMTczIDkwIDE4MQoxNTYgMTMyIDE3MwoxODEgNzQgMjA2CjE3MyAxNDggMTg5CjIyMiAxMDcgMjIyCjE5NyAxNzMgMjA2CjIzMCAyMTQgMjMwCjIzOSAyMjIgMjM5Cg==",
  "graphics/pokemon/nocthar_line/nocthar_mega/shiny.pal": "SkFTQy1QQUwKMDEwMAoxNgowIDI1NSAwCjggMjUgMzMKMTYgNDEgNDkKMjUgNjYgNzQKNDEgODIgOTAKNTggOTkgMTA3Cjk5IDE1NiAxNzMKODIgMTMyIDE0OAoxMTUgMTU2IDE3MwoxNTYgMTMyIDE3MwoxMTUgMTgxIDE5NwoxNzMgMTQ4IDE4OQoxNDggMTg5IDIxNAoxOTcgMTczIDIwNgoyMzAgMjE0IDIzMAoyMzkgMjIyIDIzOQo="
}
def add_assets():
    pass

def install(root, check):
    staged={}
    def replace(path,old,new):
        p=root/path
        s=staged.get(path,p.read_text())
        if s.count(old)!=1: raise ValueError(f"{path}: expected one anchor, found {s.count(old)}: {old[:65]}")
        staged[path]=s.replace(old,new,1)
    def append(path, s):
        if path in staged or (root/path).exists(): raise ValueError(f"Refusing to overwrite {path}")
        staged[path]=s
    replace("include/constants/species.h","SPECIES_ARCANINE_MEGA,\nSPECIES_CUSTOM_END,\n","SPECIES_ARCANINE_MEGA,\nSPECIES_LUNIMP,\nSPECIES_VEYLUP,\nSPECIES_NOCTHAR,\nSPECIES_NOCTHAR_MEGA,\nSPECIES_CUSTOM_END,\n")
    replace("include/constants/moves.h","MOVES_COUNT = MOVES_COUNT_GEN9,","MOVE_PSYCHO_REND = MOVES_COUNT_GEN9,\n    MOVES_COUNT,")
    replace("include/constants/items.h","    ITEMS_COUNT,","    ITEM_NOCTHARITE,\n    ITEMS_COUNT,")
    replace("include/constants/flags.h","#define FLAG_UNUSED_0x020    0x20 // Unused Flag","#define FLAG_NOCTHAR_RELIC    0x20 // Nocthar story reward")
    replace("src/data/moves_info.h","    [MOVE_PSYCHO_CUT] =","""    [MOVE_PSYCHO_REND] =
    {
        .name = COMPOUND_STRING("Psycho Rend"),
        .description = COMPOUND_STRING("Rends with psychic claws.\\nHigh critical-hit ratio."),
        .effect = EFFECT_HIT,
        .power = 90,
        .type = TYPE_PSYCHIC,
        .accuracy = 100,
        .criticalHitStage = 1,
        .pp = 10,
        .target = TARGET_SELECTED,
        .category = DAMAGE_CATEGORY_PHYSICAL,
        .makesContact = TRUE,
        .slicingMove = TRUE,
        .battleAnimScript = gBattleAnimMove_PsychoCut,
    },

    [MOVE_PSYCHO_CUT] =""")
    replace("src/data/items.h","    [ITEM_NIDOKINGITE] =","""    [ITEM_NOCTHARITE] =
    {
        .name = ITEM_NAME("Noctharite"),
        .price = 0,
        .holdEffect = HOLD_EFFECT_MEGA_STONE,
        .description = COMPOUND_STRING("A moonlit relic for\\nNocthar's Mega\\nEvolution."),
        .pocket = POCKET_ITEMS,
        .sortType = ITEM_TYPE_MEGA_STONE,
        .type = ITEM_USE_BAG_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_CannotUse,
        .flingPower = 80,
        .iconPic = gItemIcon_Gengarite,
        .iconPalette = gItemIconPalette_Gengarite,
    },
    [ITEM_NIDOKINGITE] =""")
    gfx=[]; decl=[]; entries=[]
    for sid,name,stats,ab,cat,ht,wt,exp,description,ev,lvl in SPECIES:
        symbol="NoctharMega" if sid=="NOCTHAR_MEGA" else name
        folder=sid.lower()
        for suffix,file,itype,ext in [("FrontPic","front.png","U32",".4bpp.smol"),("BackPic","back.png","U32",".4bpp.smol"),("Palette","normal.pal","U16",".gbapal"),("ShinyPalette","shiny.pal","U16",".gbapal")]:
            n=f"gMon{suffix}_{symbol}"
            decl.append(f"extern const {'u32' if itype=='U32' else 'u16'} {n}[];")
            gfx.append(f'const {"u32" if itype=="U32" else "u16"} {n}[] = INCGFX_{itype}("graphics/pokemon/nocthar_line/{folder}/{file}", "{ext}");')
        hp,at,de,sa,sd,sp=stats
        d=json.dumps(cat); desc=json.dumps(description)
        e=f"""    [SPECIES_{sid}] =
    {{
        .baseHP = {hp}, .baseAttack = {at}, .baseDefense = {de},
        .baseSpAttack = {sa}, .baseSpDefense = {sd}, .baseSpeed = {sp},
        .types = MON_TYPES(TYPE_DARK, TYPE_PSYCHIC),
        .catchRate = 45, .expYield = {exp}, .evYield_Attack = 1,
        .genderRatio = PERCENT_FEMALE(50), .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP, .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = {{ ABILITY_{ab}, ABILITY_{ab}, ABILITY_{ab} }},
        .bodyColor = BODY_COLOR_{"WHITE" if sid=="NOCTHAR_MEGA" else "BLACK"},
        .speciesName = _("{name}"), .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .categoryName = _({d}), .height = {ht}, .weight = {wt},
        .description = COMPOUND_STRING({desc}),
        .pokemonScale = 256, .trainerScale = 256,
        .frontPic = gMonFrontPic_{symbol}, .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0, .frontAnimFrames = sAnims_SingleFramePlaceHolder,
        .backPic = gMonBackPic_{symbol}, .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0, .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_{symbol}, .shinyPalette = gMonShinyPalette_{symbol},
        .iconSprite = gMonIcon_QuestionMark, .iconPalIndex = 0,
        .levelUpLearnset = sNoctharLineLearnset,
        .teachableLearnset = sNoctharLineTeachable,
"""
        if ev: e+=f"        .evolutions = EVOLUTION({{EVO_LEVEL, {lvl}, SPECIES_{ev}}}),\n"
        if sid in ("NOCTHAR","NOCTHAR_MEGA"):
            e+="        .formSpeciesIdTable = sNoctharLineForms, .formChangeTable = sNoctharLineChange,\n"
        if sid=="NOCTHAR_MEGA": e+="        .isMegaEvolution = TRUE,\n"
        e+="    },\n"
        entries.append(e)
    append("src/data/pokemon/nocthar_species.inc","".join(entries))
    append("src/data/pokemon/nocthar_data.h", "\n".join(decl)+"""
static const struct LevelUpMove sNoctharLineLearnset[] = {
    { .level = 1, .move = MOVE_SCRATCH },
    { .level = 1, .move = MOVE_LEER },
    { .level = 5, .move = MOVE_BITE },
    { .level = 10, .move = MOVE_QUICK_ATTACK },
    { .level = 14, .move = MOVE_CONFUSION },
    { .level = 18, .move = MOVE_PSYCHO_CUT },
    { .level = 22, .move = MOVE_SLASH },
    { .level = 27, .move = MOVE_CRUNCH },
    { .level = 32, .move = MOVE_PSYCHIC_FANGS },
    { .level = 36, .move = MOVE_PSYCHO_REND },
    { .level = 44, .move = MOVE_SWORDS_DANCE },
    { .level = 52, .move = MOVE_SUCKER_PUNCH },
    { .level = 0, .move = LEVEL_UP_MOVE_END },
};
static const u16 sNoctharLineTeachable[] = {
    MOVE_PROTECT, MOVE_REST, MOVE_SHADOW_CLAW, MOVE_PSYCHO_CUT,
    MOVE_CRUNCH, MOVE_SWORDS_DANCE, MOVE_ZEN_HEADBUTT, MOVE_UNAVAILABLE
};
static const u16 sNoctharLineForms[] = {
    SPECIES_NOCTHAR, SPECIES_NOCTHAR_MEGA, FORM_SPECIES_END
};
static const struct FormChange sNoctharLineChange[] = {
    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_NOCTHAR_MEGA, ITEM_NOCTHARITE},
    {FORM_CHANGE_FAINT, SPECIES_NOCTHAR},
    {FORM_CHANGE_END_BATTLE, SPECIES_NOCTHAR},
    {FORM_CHANGE_TERMINATOR},
};
""")
    append("src/data/graphics/nocthar_line.h","\n".join(gfx)+"\n")
    replace("src/pokemon.c",'#include "data/pokemon/species_info.h"','#include "data/pokemon/nocthar_data.h"\n#include "data/pokemon/species_info.h"')
    replace("src/pokemon.c",'#include "data/graphics/pokemon.h"','#include "data/graphics/pokemon.h"\n#include "data/graphics/nocthar_line.h"')
    replace("src/data/pokemon/species_info.h","    [SPECIES_SYNKITH] =",'    #include "nocthar_species.inc"\n    [SPECIES_SYNKITH] =')
    replace("src/random_mon_generation.c","    enum Species baseSpecies = GET_BASE_SPECIES_ID(species);\n    const struct SpeciesInfo *speciesInfo = &gSpeciesInfo[species];","    if (species >= SPECIES_LUNIMP && species <= SPECIES_NOCTHAR_MEGA)\n        return TRUE;\n    enum Species baseSpecies = GET_BASE_SPECIES_ID(species);\n    const struct SpeciesInfo *speciesInfo = &gSpeciesInfo[species];")
    replace("src/pokemon.c","    species = SanitizeSpeciesId(species);\n\n    if (gSaveBlock3Ptr != NULL && gSaveBlock3Ptr->abilityMode == RUN_ABILITIES_RANDOM)","    species = SanitizeSpeciesId(species);\n    if (species >= SPECIES_LUNIMP && species <= SPECIES_NOCTHAR_MEGA)\n        return gSpeciesInfo[species].abilities[slot];\n\n    if (gSaveBlock3Ptr != NULL && gSaveBlock3Ptr->abilityMode == RUN_ABILITIES_RANDOM)")
    replace("src/pokemon.c","enum Ability GetBoxMonAbility(struct BoxPokemon *mon)\n{","enum Ability GetBoxMonAbility(struct BoxPokemon *mon)\n{\n    enum Species noctharSpecies = GetBoxMonData(mon, MON_DATA_SPECIES);\n    if (noctharSpecies >= SPECIES_LUNIMP && noctharSpecies <= SPECIES_NOCTHAR_MEGA)\n        return gLastUsedAbility = gSpeciesInfo[noctharSpecies].abilities[0];")
    replace("src/field_specials.c","    if (item == ITEM_NIDOKINGITE || item == ITEM_STRANGE_FOSSIL || item == ITEM_ARCANITE)","    if (item == ITEM_NOCTHARITE || item == ITEM_NIDOKINGITE || item == ITEM_STRANGE_FOSSIL || item == ITEM_ARCANITE)")
    lab="data/maps/PalletTown_ProfessorOaksLab_Frlg/scripts.inc"
    replace(lab,"\tspecialvar VAR_RESULT, ChaosOakStarterIsCustom\n\tgoto_if_ne VAR_RESULT, TRUE, PalletTown_ProfessorOaksLab_EventScript_ResolveStarterChoice\n\tspecial ChooseOakStarter","\t@ Nocthar edition: keep rival resolution, skip randomized player choice.")
    replace(lab,"\tcopyvar PLAYER_STARTER_SPECIES, VAR_0x8005","\tsetvar PLAYER_STARTER_SPECIES, SPECIES_LUNIMP")
    replace(lab,"\tspecial GiveChaosOakStarter\n","\tspecial GiveChaosOakStarter\n\tmsgbox NoctharStory_Intro\n")
    replace(lab,"PalletTown_ProfessorOaksLab_EventScript_ProfOak::\n\tlock\n\tfaceplayer\n","PalletTown_ProfessorOaksLab_EventScript_ProfOak::\n\tlock\n\tfaceplayer\n\tcall_if_set FLAG_BADGE04_GET, NoctharStory_Relic\n")
    append("data/maps/PalletTown_ProfessorOaksLab_Frlg/nocthar_story.inc",r'''
NoctharStory_Relic::
    goto_if_set FLAG_NOCTHAR_RELIC, NoctharStory_Done
    msgbox NoctharStory_Stone
    giveitem ITEM_NOCTHARITE, 1
    goto_if_ne VAR_RESULT, TRUE, NoctharStory_Done
    setflag FLAG_NOCTHAR_RELIC
NoctharStory_Done::
    return

NoctharStory_Intro::
    .string "OAK: This cub was found after a\n"
    .string "strange moonlit storm.\p"
    .string "It refused every trainer who came\n"
    .string "near the lab. Until you.\p"
    .string "That crescent just lit up!\n"
    .string "It seems to have chosen you.\p"
    .string "When you've earned four badges,\n"
    .string "come back. I have a hunch.$"

NoctharStory_Stone::
    .string "OAK: I've studied the crystal that\n"
    .string "was found beside your cub.\p"
    .string "It reacts to Nocthar's thoughts,\n"
    .string "not simply its strength.\p"
    .string "It can shed its dark coat and\n"
    .string "move like silver lightning.\p"
    .string "Take this relic. Its power belongs\n"
    .string "to the two of you.$"
'''.replace("    ","\t"))
    # Include the new script at the end of the existing map script without replacing existing story.
    staged[lab]+='\n.include "data/maps/PalletTown_ProfessorOaksLab_Frlg/nocthar_story.inc"\n'
    # All anchors checked before any writes.
    if check:
        print(f"PASS: {len(staged)} source files checked; {len(ASSETS)} embedded assets ready")
        return
    for path,data in staged.items():
        p=root/path;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(data)
    for path,data in ASSETS.items():
        p=root/path;p.parent.mkdir(parents=True,exist_ok=True);p.write_bytes(base64.b64decode(data))
    print(f"Applied {len(staged)} source files and {len(ASSETS)} assets. Build and playtest required.")
if __name__ == "__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--root", type=Path, default=Path("."))
    parser.add_argument("--check", action="store_true")
    args=parser.parse_args()
    add_assets()
    install(args.root.resolve(),args.check)
