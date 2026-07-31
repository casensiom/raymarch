
// Entradas al Shader

#include <stdio.h>
#include <stdlib.h>

#define VECTOR_IMPLEMENTATION
#define MATRIX_IMPLEMENTATION
#include "matrix.h"

vec3  iResolution;              // viewport resolution (in pixels)
float iTime;                    // shader playback time (in seconds)
float iTimeDelta;               // render time (in seconds)
float iFrameRate;               // shader frame rate
int   iFrame;                   // shader playback frame
float iChannelTime[4];          // channel playback time (in seconds)
vec3  iChannelResolution[4];    // channel resolution (in pixels)
vec4  iMouse;                   // mouse pixel coords. xy: current (if MLB down), zw: click
// samplerXX iChannel0..3;          // input channel. XX = 2D/Cube
vec4  iDate;          // (year, month, day, time in seconds)
float iSampleRate;    // sound sample rate (i.e., 44100)

#define AA 1

//------------------------------------------------------------------

float
sdPlane(vec3 p) {
    return p.y;
}

float
sdBox(vec3 p, vec3 b) {
    vec3 d = vec3_sub(vec3_abs(p), b);
    return vec_min(vec_max(d.x, vec_max(d.y, d.z)), 0.0) + vec3_len(vec3_max(d, (vec3){0}));
}
float
sdSphere(vec3 p, float r) {
    return vec3_len(p) - r;
}

//------------------------------------------------------------------
float
fract(float x) {
    return x - vec_floor(x);
}

float
map(vec3 pos) {
    vec3 qos = vec3_make(fract(pos.x + 0.5) - 0.5, pos.y, pos.z);
    return vec_min(sdPlane(vec3_sub(pos, vec3_make(0.0, 0.00, 0.0))),
                   sdBox(vec3_sub(qos, vec3_make(0.0, 0.25, 0.0)), vec3_make(0.2, 0.5, 0.2)));
}

//------------------------------------------------------------------

float
calcSoftshadow(vec3 ro, vec3 rd, float mint, float tmax, float w, int technique) {
    float res = 1.0;
    float t   = mint;
    float ph  = 1e10;    // big, such that y = 0 on the first iteration

    for(int i = 0; i < 32; i++) {
        float h = map(vec3_add(ro, vec3_mul(rd, vec3_make(t, t, t))));

        // traditional technique
        if(technique == 0) {
            res = vec_min(res, h / (w * t));
        }
        // improved technique
        else {
            // use this if you are getting artifact on the first iteration, or unroll the
            // first iteration out of the loop
            // float y = (i==0) ? 0.0 : h*h/(2.0*ph);

            float y = h * h / (2.0 * ph);
            float d = vec_sqrt(h * h - y * y);
            res     = vec_min(res, d / (w * vec_max(t - y, 0.0f)));
            ph      = h;
        }

        t += h;

        if(res < 0.0001 || t > tmax)
            break;
    }
    res = vec_clamp(res, 0.0f, 1.0f);
    return res * res * (3.0 - 2.0 * res);
}

vec3
calcNormal(vec3 pos) {
    float v   = 1.0 * 0.5773 * 0.0005;
    vec2  e   = vec2_make(v, -v);
    vec3  xyy = VECTOR_GET(e, x, y, y);
    vec3  yyx = VECTOR_GET(e, y, y, x);
    vec3  yxy = VECTOR_GET(e, y, x, y);
    vec3  xxx = VECTOR_GET(e, x, x, x);

    vec3 out1 = vec3_mul(xyy, vec3_init(map(vec3_add(pos, xyy))));
    vec3 out2 = vec3_mul(yyx, vec3_init(map(vec3_add(pos, yyx))));
    vec3 out3 = vec3_mul(yxy, vec3_init(map(vec3_add(pos, yxy))));
    vec3 out4 = vec3_mul(xxx, vec3_init(map(vec3_add(pos, xxx))));
    vec3 out  = vec3_add(vec3_add(vec3_add(out1, out2), out3), out4);

    return vec3_norm(out);
}

float
castRay(vec3 ro, vec3 rd) {
    float tmin = 1.0;
    float tmax = 20.0;

#if 1
    // bounding volume
    float tp1 = (0.0 - ro.y) / rd.y;
    if(tp1 > 0.0)
        tmax = vec_min(tmax, tp1);
    float tp2 = (1.0 - ro.y) / rd.y;
    if(tp2 > 0.0) {
        if(ro.y > 1.0)
            tmin = vec_max(tmin, tp2);
        else
            tmax = vec_min(tmax, tp2);
    }
#endif

    float t = tmin;
    for(int i = 0; i < 64; i++) {
        float precis = 0.0005 * t;
        float res    = map(vec3_add(ro, vec3_mul(rd, vec3_make(t, t, t))));
        if(res < precis || t > tmax)
            break;
        t += res;
    }

    if(t > tmax)
        t = -1.0;
    return t;
}

float
calcAO(vec3 pos, vec3 nor) {
    float occ = 0.0;
    float sca = 1.0;
    for(int i = 0; i < 5; i++) {
        float h = 0.001 + 0.15 * (float)(i) / 4.0;
        float d = map(vec3_add(pos, vec3_mul(nor, vec3_make(h, h, h))));
        occ += (h - d) * sca;
        sca *= 0.95;
    }
    return vec_clamp(1.0f - 1.5f * occ, 0.0f, 1.0f);
}

vec3
render(vec3 ro, vec3 rd, int technique) {
    vec3  col = {0};
    float t   = castRay(ro, rd);

    if(t > -0.5) {
        vec3 pos = vec3_add(ro, vec3_mul(rd, vec3_make(t, t, t)));
        vec3 nor = calcNormal(pos);

        // material
        vec3 mate = vec3_make(0.3, 0.3, 0.3);

        // key light
        vec3  lig = vec3_norm(vec3_make(-0.1, 0.3, 0.6));
        vec3  hal = vec3_norm(vec3_sub(lig, rd));
        float dif = vec_clamp(vec3_dot(nor, lig), 0.0, 1.0) * calcSoftshadow(pos, lig, 0.01, 3.0, 0.1, technique);

        float spe = powf(vec_clamp(vec3_dot(nor, hal), 0.0, 1.0), 16.0) * dif *
                    (0.04 + 0.96 * powf(vec_clamp(1.0f + vec3_dot(hal, rd), 0.0, 1.0), 5.0));

        // col = vec3_mul( vec3_mul(mate , vec3_make(4.0 * dif)), vec3_make(1.00, 0.70, 0.5));
        dif *= 4.0;
        col = vec3_mul(mate, vec3_make(dif * 1.0, dif * 0.7, dif * 0.5));
        spe *= 12.0;
        col = vec3_add(col, vec3_make(spe * 1.0, spe * 0.70, spe * 0.5));

        // ambient light
        float occ   = calcAO(pos, nor);
        float amb   = vec_clamp(0.5f + 0.5f * nor.y, 0.0, 1.0);
        float light = amb * occ;
        col         = vec3_add(col, vec3_mul(mate, vec3_make(light * 0.0, light * 0.08, light * 0.1)));

        // fog
        float e = exp(-0.0005 * t * t * t);
        col     = vec3_mul(col, vec3_make(e, e, e));
    }

    return col;
}

mat3
setCamera(vec3 ro, vec3 ta, float cr) {
    vec3 cw = vec3_norm(vec3_sub(ta, ro));
    vec3 cp = vec3_make(sin(cr), cos(cr), 0.0);
    vec3 cu = vec3_norm(vec3_cross(cw, cp));
    vec3 cv = vec3_cross(cu, cw);

    mat3 ret;
    // ret.v[0] = cu;
    // ret.v[1] = cv;
    // ret.v[2] = cw;

    ret.m[0][0] = cu.x;
    ret.m[0][1] = cv.x;
    ret.m[0][2] = cw.x;
    ret.m[1][0] = cu.y;
    ret.m[1][1] = cv.y;
    ret.m[1][2] = cw.y;
    ret.m[2][0] = cu.z;
    ret.m[2][1] = cv.z;
    ret.m[2][2] = cw.z;

    return ret;
}

vec4
mainImage(vec2 fragCoord) {
    // camera
    float an = 12.0 - sin(0.1 * iTime);
    vec3  ro = vec3_make(3.0 * cos(0.1 * an), 1.0, -3.0 * sin(0.1 * an));
    vec3  ta = vec3_make(0.0, -0.4, 0.0);
    // camera-to-world transformation
    mat3 ca = setCamera(ro, ta, 0.0);

    int technique = (fract(iTime / 2.0) > 0.5) ? 1 : 0;

    vec3 tot = (vec3){0};
#if AA > 1
    for(int m = 0; m < AA; m++)
        for(int n = 0; n < AA; n++) {
            // pixel coordinates
            vec2 o = vec2_make((float)(m), (float)(n)) / (float)(AA)-0.5;
            // vec2 p = (-iResolution.xy + 2.0 * (fragCoord + o)) / iResolution.y;
            vec2 p = vec2_div(vec2_add(vec2_make(-iResolution.x, -iResolution.y), vec2_mul(vec2_make(2, 2), vec2_add(fragCoord, o))),
                              vec2_make(iResolution.y, iResolution.y));
#else
    // vec2 p = (-iResolution.xy + 2.0*fragCoord)/iResolution.y;
    vec2 p = vec2_div(vec2_add(vec2_make(-iResolution.x, -iResolution.y), vec2_mul(vec2_make(2, 2), fragCoord)),
                      vec2_make(iResolution.y, iResolution.y));
#endif

            // ray direction
            vec3 rd = mat3_mul_vec3(ca, vec3_norm(vec3_make(p.x, p.y, 2.0)));

            // render
            vec3 col = render(ro, rd, technique);

            // gamma
            col = vec3_pow(col, vec3_make(0.4545, 0.4545, 0.4545));

            tot = vec3_add(tot, col);
#if AA > 1
        }
    tot /= float(AA * AA);
#endif

    return vec4_make(tot.x, tot.y, tot.z, 1.0);
}

vec4
secondImage(vec2 fragCoord) {
    // GLSL Shader:
    // vec2
    // p=(FC.xy*2.-r)/r.y,l,i,v=p*(l+=4.-4.*abs(.7-dot(p,p)));for(;i.y++<8.;o+=(sin(v.xyyx)+1.)*abs(v.x-v.y))v+=cos(v.yx*i.y+i+t)/i.y+.7;o=tanh(5.*exp(l.x-4.-p.y*vec4(-1,1,2,0))/o);

    // vec2 p=(FC.xy*2.-r)/r.y,l,i,v=p*(l+=4.-4.*abs(.7-dot(p,p)));
    vec4 o  = {0};
    vec2 FC = fragCoord;
    vec2 r  = VECTOR_GET(iResolution, x, y);
    vec2 p  = vec2_div(vec2_sub(vec2_mul(FC, vec2_init(2.0f)), r), vec2_init(r.y));
    vec2 l  = {0};
    vec2 i  = {0};
    l       = vec2_add(l, vec2_init(4.0f - 4.0f * vec_abs(0.7f - vec2_dot(p, p))));
    vec2 v  = vec2_mul(p, l);
    // for(;i.y++<8.;o+=(sin(v.xyyx)+1.)*abs(v.x-v.y))
    for(; i.y++ < 8.0f;
        o = vec4_add(o, vec4_mul(vec4_add(vec4_sin(VECTOR_GET(v, x, y, y, x)), vec4_init(1.0f)), vec4_init(vec_abs(v.x - v.y))))) {
        // v += cos(v.yx*i.y + i + t) / i.y + .7;
        vec2 cosVal = vec2_cos(vec2_add(vec2_add(vec2_mul(VECTOR_GET(v, y, x), vec2_init(i.y)), i), vec2_init(iTime)));
        v           = vec2_add(v, vec2_add(vec2_div(cosVal, vec2_init(i.y)), vec2_init(.7f)));
    }

    float vv = l.x - 4.;
    // o = tanh(5. * exp(l.x - 4. - p.y * vec4(-1,1,2,0)) / o);
    vec4 ex = vec4_exp(vec4_sub(vec4_init(vv), vec4_mul(vec4_init(p.y), vec4_make(-1, 1, 2, 0))));
    o       = vec4_tanh(vec4_div(vec4_mul(vec4_init(5.), ex), o));
    return o;

    // vec4 o  = {0};
    // vec2 FC = fragCoord;
    // vec2 r  = VECTOR_GET(iResolution, x, y);

    // // p = (FC.xy*2.0 - r) / r.y
    // vec2 p = vec2_div(vec2_sub(vec2_mul(FC, vec2_init(2.0f)), r), vec2_init(r.y));

    // // l, i empiezan en (0,0) por convención de shader-golf (twigl zero-init)
    // vec2 l = {0};
    // vec2 i = {0};

    // // l += 4.0 - 4.0*abs(0.7 - dot(p,p))   -> como l parte de 0, l queda fijado a este valor
    // l = vec2_add(l, vec2_init(4.0f - 4.0f * vec_abs(0.7f - vec2_dot(p, p))));

    // // v = p * l   (usando el l YA actualizado)
    // vec2 v = vec2_mul(p, l);

    // // for(; i.y++ < 8.0; o += (sin(v.xyyx)+1.0)*abs(v.x-v.y))
    // //     v += cos(v.yx*i.y + i + t)/i.y + 0.7;
    // for(; i.y++ < 8.0f;
    //     o = vec4_add(o, vec4_mul(vec4_add(vec4_sin(VECTOR_GET(v, x, y, y, x)), vec4_init(1.0f)), vec4_init(vec_abs(v.x - v.y))))) {
    //     vec2 cosArg = vec2_add(vec2_add(vec2_mul(VECTOR_GET(v, y, x), vec2_init(i.y)), i), vec2_init(iTime));
    //     v           = vec2_add(v, vec2_add(vec2_div(vec2_cos(cosArg), vec2_init(i.y)), vec2_init(0.7f)));
    // }

    // // o = tanh(5.0 * exp(l.x - 4.0 - p.y*vec4(-1,1,2,0)) / o)
    // float vv = l.x - 4.0f;
    // vec4  ex = vec4_exp(vec4_sub(vec4_init(vv), vec4_mul(vec4_init(p.y), vec4_make(-1.0f, 1.0f, 2.0f, 0.0f))));
    // o        = vec4_tanh(vec4_div(vec4_mul(vec4_init(5.0f), ex), o));

    // return o;
}
vec4
thirdImage(vec2 fragCoord) {
    // GLSL Shader:
    // for(float z,d,i;i++<5e1;z+=d,o+=(.9+sin(i*.1-vec4(6,1,2,0)))/d/d/z+d*z/vec4(4,2,1,0)){vec3
    // p=z*normalize(FC.rgb*2.-r.xyx);for(d=0.;d++<9.;)p+=.4*sin(p.yzx*d-z+t+i)/d+.5;d=length(vec4(abs(p.y+p.z*.5),sin(p-z)/7.))/(4.+z*z/1e2);}o=tanh(o/2e3);

    vec4 o  = {0};
    vec2 FC = fragCoord;
    vec2 r  = VECTOR_GET(iResolution, x, y);

    // z, d, i sin inicializador en GLSL golfeado => se asumen 0.0
    float z = 0.0f;
    float d = 0.0f;
    float i = 0.0f;

    // for(float z,d,i; i++ < 5e1; z += d, o += (.9+sin(i*.1-vec4(6,1,2,0)))/d/d/z + d*z/vec4(4,2,1,0))
    while(i++ < 5e1) {
        // vec3 p = z * normalize(FC.rgb*2. - r.xyx);
        vec3 fc3 = vec3_make(FC.x, FC.y, 0.0f);
        vec3 r3  = vec3_make(r.x, r.y, r.x);
        vec3 p   = vec3_mul(vec3_norm(vec3_sub(vec3_mul(fc3, vec3_init(2.0f)), r3)), vec3_init(z));

        // for(d = 0.; d++ < 9.;) p += .4 * sin(p.yzx*d - z + t + i)/d + .5;
        d = 0.0f;
        while(d++ < 9.0f) {
            vec3 pyzx = VECTOR_GET(p, y, z, x);
            vec3 arg  = vec3_add(vec3_add(vec3_sub(vec3_mul(pyzx, vec3_init(d)), vec3_init(z)), vec3_init(iTime)), vec3_init(i));
            vec3 term = vec3_add(vec3_div(vec3_mul(vec3_sin(arg), vec3_init(0.4f)), vec3_init(d)), vec3_init(0.5f));
            p         = vec3_add(p, term);
        }

        // d = length(vec4(abs(p.y+p.z*.5), sin(p-z)/7.)) / (4. + z*z/1e2);
        float comp0 = vec_abs(p.y + p.z * 0.5f);
        vec3  sinpz = vec3_div(vec3_sin(vec3_sub(p, vec3_init(z))), vec3_init(7.0f));
        vec4  lv    = vec4_make(comp0, sinpz.x, sinpz.y, sinpz.z);
        d           = vec4_len(lv) / (4.0f + z * z / 100.0f);

        // step: z += d, o += (.9+sin(i*.1-vec4(6,1,2,0)))/d/d/z + d*z/vec4(4,2,1,0)
        z += d;
        vec4 sinTerm = vec4_add(vec4_init(0.9f), vec4_sin(vec4_sub(vec4_init(i * 0.1f), vec4_make(6.0f, 1.0f, 2.0f, 0.0f))));
        vec4 term1   = vec4_div(vec4_div(vec4_div(sinTerm, vec4_init(d)), vec4_init(d)), vec4_init(z));
        vec4 term2   = vec4_div(vec4_init(d * z), vec4_make(4.0f, 2.0f, 1.0f, 0.0f));
        o            = vec4_add(o, vec4_add(term1, term2));
    }

    // o = tanh(o / 2e3);
    o = vec4_tanh(vec4_div(o, vec4_init(2000.0f)));
    return o;
}

vec4
fourdImage(vec2 fragCoord) {
    // GLSL
    // void main(){vec2 r=resolution,p=(gl_FragCoord.xy*2.-r)/min(r.x,r.y)-mouse;for(int
    // i=0;i<8;++i){p.xy=abs(p)/dot(p,p)-vec2(.9+cos(time*.2)*.4);}gl_FragColor=vec4(p.xxy,1);}

    vec2 r = VECTOR_GET(iResolution, x, y);
    vec2 p = vec2_div(vec2_sub(vec2_mul(fragCoord, vec2_init(2.)), r), vec2_init(vec_min(r.x, r.y)));
    for(int i = 0; i < 8; ++i) {
        p = vec2_sub(vec2_div(vec2_abs(p), vec2_init(vec2_dot(p, p))), vec2_init(.9 + vec_cos(iTime * .2) * .4));
    }
    return vec4_make(p.x, p.x, p.y, 1);
}

int
main(void) {
    int w      = 16 * 60;
    int h      = 9 * 60;
    int frames = 50;

    iResolution = vec3_make((float)w, (float)h, 1.0f);
    char buff[512];
    for(int f = 0; f < frames; ++f) {
        iTime = (float)f / frames;
        snprintf(buff, sizeof(buff), "out/output-%02d.ppm", f);
        const char *file_path = buff;
        FILE       *fp        = fopen(file_path, "wb");
        fprintf(fp, "P6\n");
        fprintf(fp, "%d %d\n", w, h);
        fprintf(fp, "255\n");
        for(int y = 0; y < h; y++) {
            for(int x = 0; x < w; x++) {
                vec2 fragCoord = vec2_make(x, h - y);
#if 1
                vec4 color = secondImage(fragCoord);
#elif 0
                vec4 color = thirdImage(fragCoord);
#elif 0
                vec4 color = fourdImage(fragCoord);
#elif 0
                vec4 color = mainImage(fragCoord);
#endif
                color = vec4_clamp(color, vec4_init(0.0f), vec4_init(1.0f));
                fputc((int)roundf(color.x * 255.0f), fp);
                fputc((int)roundf(color.y * 255.0f), fp);
                fputc((int)roundf(color.z * 255.0f), fp);
            }
        }
        fclose(fp);
        printf("Image %02d generated.\n", f);
    }

    return 0;
}