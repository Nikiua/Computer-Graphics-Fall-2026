# team20 · Fire Station

This folder belongs to your team alone. Do not change anything outside
`teams/team20/`; CI rejects a pull request that does.

## Members

| Name | Student ID | GitHub |
|---|---|---|
| Motahareh Taghipour | 40031010 | https://github.com/moti-taghipour |
| Nika Feyzi | 40231043 | https://github.com/Nikiua |


## Place

- Plot: SV-2
- Place from `city/places.json`: Fire Station
- The idea in one paragraph: Our project represents a fire station and its surrounding facilities. The main building is designed as a two-storey fire station, accompanied by a fire watch tower and a firefighter training area. The environment also includes fire trucks, fire hydrants, roads, parking spaces, street lamps, trees, and other elements related to a fire station. The goal is to create a recognizable and functional fire station environment while demonstrating the required computer graphics concepts.

## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 | Static plot: two-storey station (3 engine bays, 7 windows, flame emblem, hinged office door), 15 m training tower, training yard, fire truck with raised ladder, 5 hydrants, 12 trees, 6 street lamps, staff parking lot, 6 planters, grass/asphalt/sidewalk/markings; display list for static geometry | Done |
| 2 | | |
| 3 | | |

## Keys

| Key | What it does |
|---|---|
| F3 | City key: shows `draw()` time (phase 1 has no keys of its own) |
| F12 | City key: saves a screenshot |

## 1. نقشهٔ از بالا

> تصویر هوایی : ![Top View](report/top_view.png)


| سازه | مرکز (x, z) | ابعاد (متر) | ارتفاع |
|---|---|---|---|
| ایستگاه (STATION) | (0, −20) | ۳۰ × ۱۴ | ۹ تا بام؛ با پدیمان ≈ ۱۲٫۹ |
| برج آموزشی (TOWER) | (26, −20) | ۹ × ۹ (سکو) | ≈ ۱۵٫۳ |
| محوطهٔ تمرین (TRAINING_YARD) | (26, −3) | ۱۵ × ۱۲ | ۵٫۵ (قاب بالارفتن) |
| ماشین آتش‌نشانی (FIRE_TRUCK) | (−9٫۲۵, −2٫۵) با `rotY = 90°` | ≈ ۱۶ × ۲٫۷ (با نردبان) | ≈ ۶٫۵ |
| پارکینگ پرسنل | x ∈ [−37, −17]، z ∈ [0, 24] | ۲۰ × ۲۴ | — |

---

## 2. جدول حداقل‌ها

| ردیف جدول ۱ | مقدار در پلات ما | فایل و تابع |
|---|---|---|
| زمین و مسیرها | چمن کل پلات (y=0.01)، آسفالت جلوی ایستگاه (0.02)، ۶ قطعه پیاده‌رو (0.03)، خط‌کشی ۷ جای‌پارک + خط وسط‌چین (0.04)، پارکینگ پرسنل، ۶ باغچه، ۱۲ درخت | `Ground.cpp`: `drawGround()`؛ `Landscape.cpp`: `drawLandscape()`, `drawTrees()` |
| سازه‌های اصلی | **۳ سازه**: ایستگاه (۱۴۱ جزء، ۲ طبقه، ۹ متر تا بام)، برج (۱۰ جزء، ≈۱۵٫۳ متر)، محوطهٔ تمرین (۲۹ جزء) | `Station.cpp`: `drawStation()`؛ `Tower.cpp`: `drawTower()`؛ `Props.cpp`: `drawFirefighterTrainingArea()` |
| شیء شاخص | ماشین آتش‌نشانی با نردبان بالا‌رفته، ≈۱۵۰ جزء، ارتفاع ≈ ۶٫۵ متر | `Vehicles.cpp`: `drawFireTruck()` |
| تبدیل‌های پایه | هر سه تبدیل در همهٔ فایل‌ها؛ مقیاس غیریکنواخت در ده‌ها جزء (دیوار، سقف، برج، چرخ، بوته)؛ دوران حول محور غیر از y در چند جا (بخش ۴) | `Station.cpp`, `Tower.cpp`, `Vehicles.cpp`, `Landscape.cpp` |
| دوران حول نقطه | **۲ جزء**: نردبان حول لولای پایه (`Rx 35°`) و در اداری حول لولای کناری (`Ry −60°`) | `Vehicles.cpp`: `drawRaisedLadder()`؛ `Station.cpp`: `drawOfficeDoor()` |
| استفادهٔ دوباره | **۵ تابع** با ≥ ۵ نمونه: `drawTree` (۱۲)، `drawWindow` (۷)، `drawLamp` (۶)، `drawPlanter` (۶)، `drawFireHydrant` (۵) | `Landscape.cpp`, `Station.cpp`, `Props.cpp` |
| شکل دست‌ساز | **۲ شکل اصلی**: `drawBipyramid` (۱۲ وجه) و `drawFrustum` (۶ وجه)؛ علاوه بر آن `hydrantCylinder` (۶۰ وجه) و `hydrantBox` (۶ وجه) در `Props.cpp` | `Landscape.cpp`: `drawBipyramid()`, `drawFrustum()` |
| سلسله‌مراتب | ایستگاه با ۴ سطح؛ در سطح آخر (برگ‌ها) ۱۴۱ جزء (≥ ۱۲) | `Station.cpp`: `drawStation()` |

**نکتهٔ ساختاری:** مکان و زاویهٔ هر سازه (`STATION`, `TOWER`, `TRAINING_YARD`, `FIRE_TRUCK`, `HYDRANTS[]`, `PLANTERS[]`, `CARS[]`, …) و همهٔ اندازه‌ها در `Layout.h` و `LandscapeData.h` به‌صورت `struct` و ثابت نام‌دار نگه‌داری می‌شوند و تابع‌های رسم فقط در دستگاه مختصات محلی خود رسم می‌کنند. ابعاد زمین و ردیف درخت‌ها از `plot.width` و `plot.depth` خوانده می‌شود. هندسهٔ ثابت یک بار در `init()` در یک display list ساخته می‌شود و `draw()` فقط `glCallList` را صدا می‌زند.


## 3. ریاضی در کد (Code in Math)

### دنبالهٔ تبدیل نردبان ماشین

در `drawRaisedLadder()` (فایل `Vehicles.cpp`) نردبان با زاویهٔ ثابت ۳۵° حول لولای پشت ماشین بالا می‌رود. نقطهٔ لولا در دستگاه محلی ماشین:

`p = (0, 2.35, −1.25)`

```cpp
glTranslatef(0.0f, LADDER_HINGE_Y, LADDER_HINGE_Z);      // T(p)
glRotatef(LADDER_RAISE_DEG, 1.0f, 0.0f, 0.0f);           // R  (35°, حول محور x)
glTranslatef(0.0f, -LADDER_HINGE_Y, -LADDER_HINGE_Z);    // T(-p)
```

ماتریس کامل یک رأس از ریل نردبان تا دستگاه پلات:

```
M = T(x_f, 0, z_f) · R_y(90°) · T(p) · R_x(35°) · T(−p) · T(±0.32, 2.35, −4.25) · T(0, h/2, 0) · S(0.13, 0.18, 6.0)
```

| عامل | نقش | محل در کد |
|---|---|---|
| `T(x_f, 0, z_f)` | جای ماشین در پلات: `(−9.25, 0, −2.5)` از `FIRE_TRUCK` | `drawFireTruckAt()` |
| `R_y(90°)` | چرخاندن ماشین تا طول آن در راستای x قرار گیرد | `drawFireTruckAt()` |
| `T(p) · R_x(35°) · T(−p)` | دوران حول لولا (نه حول مبدأ ماشین) | `drawRaisedLadder()` |
| `T(±0.32, 2.35, −4.25)` | جای ریل راست/چپ نردبان در دستگاه ماشین | `drawRaisedLadder()` |
| `T(0, h/2, 0) · S(w,h,d)` | نشاندن جعبهٔ واحد روی `y = 0` و کشیدن آن به ابعاد ریل (مقیاس غیریکنواخت) | `solidBox()` |

چون یک رأس از راست به چپ تبدیل می‌شود، ترتیب اجرا این است: ۱) مقیاس و جابه‌جایی ریل، ۲) `T(−p)` لولا را به مبدأ می‌برد، ۳) `R_x(35°)` دوران می‌دهد، ۴) `T(p)` لولا را به جای اول بازمی‌گرداند، ۵) ماشین چرخانده و در پلات قرار می‌گیرد.

ماتریس همگن `T(p)·R_x(35°)·T(−p)` برای `c = cos 35° ≈ 0.81915` و `s = sin 35° ≈ 0.57358`:

```
        | 1   0    0     0       |
  M_h = | 0   c   −s   −0.29198  |
        | 0   s    c   −1.57396  |
        | 0   0    0     1       |
```

درایه‌های ستون چهارم از `t = p − R·p` به دست می‌آیند:
`t_y = 2.35 − (c·2.35 − s·(−1.25)) = −0.29198` و `t_z = −1.25 − (s·2.35 + c·(−1.25)) = −1.57396`.

**بررسی:** لولا `p` ثابت می‌ماند. `M_h · (0, 2.35, −1.25, 1)ᵀ = (0, 2.35, −1.25, 1)ᵀ` و در پلات نقطهٔ `(−10.5, 2.35, −2.5)` است.

---



## 6. سهم هر عضو، منابع و ابزارهای هوش مصنوعی

| بخش | مسئول |
|---|---|
| `Layout.h`, `Ground.cpp`, `Station.cpp`, `MyZone.cpp` (زیرساخت، زمین، ایستگاه، display list) | `[Nika]` |
| `Tower.cpp`, `Props.cpp` (برج، محوطهٔ تمرین، هیدرانت‌ها)، `Vehicles.cpp` (ماشین آتش‌نشانی) | `[Motahareh]` |
| `Landscape.cpp`, `LandscapeData.h` (درخت‌ها، چراغ‌ها، شکل‌های دست‌ساز، باغچه‌ها، پارکینگ) | مشترک |
| گزارش، عکس‌ها، بررسی نهایی `check` و `lint` | مشترک |


## 7.منابع:
**منابع بیرونی:** اسلایدهای درس و مستند فاز ۱ پروژه.

**ابزارهای هوش مصنوعی:** ChatGPT و Claude 


## 8. نتایج `check`

CityLab check  team20  plot SV-2

  PASS  folder size            0.1 MB in 18 files (limit 15 MB)
  PASS  starts and runs        90 frames without exceptions
  PASS  fast enough            draw() 1.21 ms on average, 12.19 ms at most
  PASS  vertex budget          51 309 of 100 000 vertices per frame
  PASS  stays inside the plot  every vertex is inside 80 x 100 m, up to 40 m
  INFO  moving geometry        no moving geometry found in one second (colour or texture animation is not detected)
  PASS  lights                 0 own lights by day, 0 at night
  PASS  textures               0 of 16 textures, 1 colliders
  PASS  the gate is open       a visitor can walk in through the 10 m gate
  PASS  OpenGL usage           balanced glBegin/glEnd, push/pop and display lists

result: PASS (0 failed, 0 warnings)
report: build/check/team20.json
screenshots: build/check/team20/
report: build\check\team20.json   screenshots: build\check\team20

lint team20
  ok    15 source files, 0.1 MB, no rule broken

  ## 9. تصاویر (کلید F12)

1. از دروازه در ارتفاع دید بازدیدکننده (۱٫۷ متر): ![gate view](report/view_gate.png)
2. از بالا: ![Top View](report/top_view.png)
3. نمای نزدیک ماشین آتش‌نشانی: ![fire truck](report/view_truck.png)


## 10. درخت دستگاه‌های مختصات ایستگاه (بخش ۶ پروژه)

![Coordinate Hierarchy](report/Coordinate%20Hierarchy%20for%20a%20Fire%20Station.png)

---