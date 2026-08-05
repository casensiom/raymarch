
// Entradas al Shader

#include <stdio.h>
#include <stdlib.h>

#define VECTOR_IMPLEMENTATION
#define MATRIX_IMPLEMENTATION
#include "matrix.h"

vec3 iResolution;           // viewport resolution (in pixels)
float iTime;                // shader playback time (in seconds)
float iTimeDelta;           // render time (in seconds)
float iFrameRate;           // shader frame rate
int iFrame;                 // shader playback frame
float iChannelTime[4];      // channel playback time (in seconds)
vec3 iChannelResolution[4]; // channel resolution (in pixels)
vec4 iMouse;                // mouse pixel coords. xy: current (if MLB down), zw: click
// samplerXX iChannel0..3;          // input channel. XX = 2D/Cube
vec4 iDate;        // (year, month, day, time in seconds)
float iSampleRate; // sound sample rate (i.e., 44100)

#define AA 3

//------------------------------------------------------------------

float sdPlane(vec3 p)
{
    return p.y;
}

float sdBox(vec3 p, vec3 b)
{
    vec3 d = vec3_sub(vec3_abs(p), b);
    return vec_min(vec_max(d.x, vec_max(d.y, d.z)), 0.0) + vec3_len(vec3_max(d, (vec3){0}));
}

float sdSphere(vec3 p, float r)
{
    return vec3_len(p) - r;
}

//------------------------------------------------------------------
vec3 reflect(vec3 I, vec3 N)
{
    return vec3_sub(I, vec3_mul(vec3_init(2.0 * vec3_dot(N, I)), N));
}

float smoothstep(float edge0, float edge1, float x)
{
    float t = vec_clamp((x - edge0) / (edge1 - edge0), 0, 1);
    return t * t * (3.0 - 2.0 * t);
}

float map(vec3 pos)
{
    vec3 qos = vec3_make(vec_fract(pos.x + 0.5) - 0.5, pos.y, pos.z);
    return vec_min(sdPlane(vec3_sub(pos, vec3_make(0.0, 0.00, 0.0))),
                   sdBox(vec3_sub(qos, vec3_make(0.0, 0.25, 0.0)), vec3_make(0.2, 0.5, 0.2)));
}

//------------------------------------------------------------------
#define PI 3.14159265359
#define PI_QUAD PI * 0.25
#define rot(a) mat2_from_vec4(vec4_cos(vec4_add(vec4_init(a), vec4_mul(vec4_init(PI_QUAD), vec4_make(0, 6, 2, 0)))))
#define FOV 2.0
#define HEX vec2_make(1, 1.73205080757)

#define LIGHT_ENABLE
#define LIGHT_FREQ 0.3
#define LIGHT_COLOR vec3_make(0.05, 0.2, 0.8)

// Dave Hoskins hash
float hash13(vec3 p3)
{
    p3 = vec3_fract(vec3_mul(p3, vec3_init(.1031)));
    vec3 p3_shifted = vec3_add(VECTOR_GET(p3, y, z, x), vec3_init(19.19));
    p3 = vec3_add(p3, vec3_init(vec3_dot(p3, p3_shifted)));
    return vec_fract((p3.x + p3.y) * p3.z);
}

// hexagonal tiling
vec2 hexCenter(vec2 p)
{
    vec2 p05 = vec2_init(0.5);
    vec2 centerA = vec2_div(vec2_add(vec2_floor(vec2_mul(p, HEX)), p05), HEX);
    vec2 centerB = vec2_sub(
        vec2_div(
            vec2_add(
                vec2_floor(vec2_mul(vec2_mul(vec2_add(p, HEX), p05), HEX)), p05),
            HEX),
        vec2_mul(HEX, p05));
    vec2 a = vec2_sub(p, centerA);
    vec2 b = vec2_sub(p, centerB);
    return vec2_dot(a, a) < vec2_dot(b, b) ? centerA : centerB;
}

// control sphere height
vec3 getSphereCenter(vec2 c)
{
    return vec3_make(c.x, c.y, vec_sin(c.x - c.y * 4.3 + iTime) * 0.2);
}

// main distance function, returns v4 as v.x = distance and v.yzw = color
vec4 de(vec3 p, vec3 dir, float r)
{
    // translate and get the center
    p = vec3_add(p, vec3_make(iTime, iTime, 0));
    vec2 center = hexCenter(VECTOR_GET(p, x, y));
    // find out where the red light is
    float red = floor(iTime * LIGHT_FREQ) + 0.5;
    float fRed = smoothstep(0.5, 0.0, vec_abs(vec_fract(iTime * LIGHT_FREQ) - 0.5));
    vec3 centerRed = getSphereCenter(hexCenter(vec2_add(vec2_init(red / LIGHT_FREQ), vec2_make(0.5, 1.5))));

#ifndef LIGHT_ENABLE
    fRed = 0.0;
#endif

    // accumulate distance and color
    float d = 9e9;
    vec3 color = vec3_init(0);
    float colorAcc = 0.0;
    for (int i = 0; i < 7; i++)
    {
        float theta = (float)(i) * (2.0 * PI / 6.0);
        vec2 offset = vec2_mul(vec2_make(vec_sin(theta), vec_cos(theta)), vec2_init(vec_min(1.0 / HEX.y, (float)(i))));
        vec3 sphere = getSphereCenter(vec2_add(center, offset));
        vec3 inCenter = vec3_sub(p, sphere);
        float len = vec3_len(inCenter);
        vec3 norm = vec3_div(inCenter, vec3_init(len));
        vec3 toRed = vec3_sub(sphere, centerRed);

        // select the nearest sphere
        float dist = len - 0.3;
        d = vec_min(d, dist);

        // colors and light
        vec3 albedo = vec3_init(vec_sin(sphere.x * 90.0 + sphere.y * 80.0) * 0.45 + 0.5);
        vec3 colorHere = {0};

        if (vec3_dot(toRed, toRed) < 0.001)
        {
            albedo = vec3_mix(albedo, vec3_init(0.0), fRed);
            colorHere = vec3_add(colorHere, vec3_mul(LIGHT_COLOR, vec3_init(fRed * 4.0)));
        }
        else
        {
            vec3 lightDir = vec3_sub(centerRed, p);
            float len = vec3_dot(lightDir, lightDir);
            float inversesqrt = 1.0 / vec_sqrt(len);
            lightDir = vec3_mul(lightDir, vec3_init(inversesqrt));
            vec3 col = vec3_mul(LIGHT_COLOR, vec3_init(fRed / (len + 1.0) * 2.0));
            vec3 albedo_col = vec3_mul(albedo, col);

            float val_max = vec_max(0.0, vec3_dot(norm, lightDir) + 0.5 / len);
            float val_pow = vec_pow(vec_max(0.0, vec3_dot(lightDir, reflect(dir, norm))), 8.0);
            colorHere = vec3_add(colorHere, vec3_mul(albedo_col, vec3_init(val_max)));
            colorHere = vec3_add(colorHere, vec3_mul(albedo_col, vec3_init(val_pow)));
        }

        const vec3 lightDir = vec3_norm(vec3_make(1, -1, 3));
        colorHere = vec3_add(colorHere, vec3_mul(albedo, vec3_init(vec_max(0.0, vec3_dot(lightDir, norm)))));
        colorHere = vec3_add(colorHere, vec3_mul(albedo, vec3_init(vec_pow(vec_max(0.0, vec3_dot(lightDir, reflect(dir, norm))), 8.0))));

        // accumulate color across neighborhood
        float alpha = vec_max(0.0001, smoothstep(r, -r, dist));
        color = vec3_add(color, vec3_mul(colorHere, vec3_init(alpha)));
        colorAcc += alpha;
    }

    color = vec3_div(color, vec3_init(colorAcc));
    return vec4_make(d, color.x, color.y, color.z);
}

vec4 mainImage(vec2 fragCoord)
{
    // https://www.shadertoy.com/view/4scBW8

    vec2 uv = vec2_div(vec2_sub(fragCoord, vec2_mul(VECTOR_GET(iResolution, x, y), vec2_init(0.5))), VECTOR_GET(iResolution, y, y));
    vec3 from = vec3_make(0, 0, 1.2);
    vec3 dir = vec3_norm(vec3_make(uv.x, uv.y, -1.0 / tan(FOV * 0.5)));
    // dir.yz *= rot(-0.85);
    // dir.xy *= rot(0.2);
    dir.yz = mat2_mul_vec2(rot(-0.85), dir.yz);
    dir.xy = mat2_mul_vec2(rot(0.2), dir.xy);

    float focal = 2.5;
    // if (iMouse.z > 0.5)
    //     focal = 1.0 + iMouse.y / iResolution.y * 4.0;
    float sinPix = vec_sin(FOV / iResolution.y);
    vec4 acc = vec4_make(0, 0, 0, 1);
    vec4 output = de(from, dir, 0.0);
    float totdist = VECTOR_GET(output, x);
    // vec3 dummy = VECTOR_GET(output, y, z, w);
    totdist *= hash13(vec3_make(fragCoord.x, fragCoord.y, iFrame));
    for (int i = 0; i < 100; i++)
    {
        vec3 p = vec3_add(from, vec3_mul(vec3_init(totdist), dir));
        float r = vec_max(totdist * sinPix, vec_abs((totdist - focal) * 0.1));
        output = de(p, dir, r);
        float dist = VECTOR_GET(output, x);
        vec3 color = VECTOR_GET(output, y, z, w);

        // cone trace the surface
        float alpha = smoothstep(r, -r, dist);
        vec3 coltmp = vec3_mul(vec3_mul(color, vec3_init(alpha)), vec3_init(acc.w));
        vec4 tmp = vec4_make(coltmp.x, coltmp.y, coltmp.z, 0);
        acc = vec4_add(acc, tmp); // acc.w * (alpha * color);
        acc.w *= (1.0 - alpha);

        // hit a surface, stop
        if (acc.w < 0.01)
            break;
        // continue forward
        totdist += vec_max(vec_abs(dist), r * 0.5);
    }

    vec4 fragColor = vec4_clamp(acc, vec4_init(0.0), vec4_init(1.0));
    fragColor = vec4_pow(fragColor, vec4_init(1.0 / 2.2));
    fragColor.w = 1.0;
    return fragColor;
}
//------------------------------------------------------------------
// The MIT License
// Copyright © 2025 Inigo Quilez
// Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions: The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

// sdgLink() returns the link SDF and its gradient at the same time.
// This means the normal to the box surface can be used during the
// raymarch loop rather inexpensivelly (compared to sampling the SDF
// multiple times to evaluate a normal for it).
//
// It's the 3D version of https://www.shadertoy.com/view/wlcXD2
//
// List of other 3D distances+gradients/normals:
//   https://iquilezles.org/articles/distgradfunctions3d
// and
//   https://www.shadertoy.com/playlist/cXccR2

// .x = f(p)
// .y = ∂f(p)/∂x
// .z = ∂f(p)/∂y
// .w = ∂f(p)/∂z
// .yzw = ∇f(p) with ‖∇f(p)‖ = 1
vec4 sdgLink(vec3 p, float le, float r1, float r2)
{
    vec3 q = vec3_make(p.x, p.y - vec_clamp(p.y, -le, le), p.z);
    float w = vec2_len(q.xy);
    float l = vec2_len(vec2_make(w - r1, q.z));
    vec2 tmp1 = vec2_mul(vec2_init(r1), vec2_div(q.xy, vec2_init(w)));
    vec3 tmp2 = vec3_div(vec3_sub(q, vec3_make(tmp1.x, tmp1.y, 0.0)), vec3_init(l));
    return vec4_make(l - r2, tmp2.x, tmp2.y, tmp2.z);
}

vec4 sdgMap(vec3 pos)
{
    // animate
    pos.y += 0.5 * iTime;

    // paramteres
    const float le = 0.13, r1 = 0.2, r2 = 0.09;

    // make a chain out of sdLink's
    vec3 a = pos;
    a.y = vec_fract(a.y) - 0.5;
    vec3 b = pos;
    b.y = vec_fract(b.y + 0.5) - 0.5;

    vec4 sdg1 = sdgLink(a, le, r1, r2);
    vec4 sdg2 = sdgLink(VECTOR_GET(b, z, y, x), le, r1, r2);

    return sdg1.x < sdg2.x ? sdg1 : VECTOR_GET(sdg2, x, w, z, y);
}

vec4 linkImage(vec2 fragCoord)
{
    // camera movement
    float an = 0.5 * (iTime - 10.0);
    vec3 ro = vec3_mul(vec3_init(1.4), vec3_make(1.0 * cos(an), 0.5, 1.0 * sin(an)));
    vec3 ta = {0};
    // camera matrix
    vec3 ww = vec3_norm(vec3_sub(ta, ro));
    vec3 uu = vec3_norm(vec3_cross(ww, vec3_make(0.0, 1.0, 0.0)));
    vec3 vv = vec3_norm(vec3_cross(uu, ww));

    // render
    vec3 tot = {0};
#if AA > 1
    for (int m = 0; m < AA; m++)
        for (int n = 0; n < AA; n++)
        {
            // pixel coordinates
            vec2 o = vec2_sub(vec2_div(vec2_make((float)(m), (float)(n)), vec2_init((float)(AA))), vec2_init(0.5));
            vec2 p = vec2_div(vec2_sub(vec2_mul(vec2_init(2.0), vec2_add(fragCoord, o)), iResolution.xy), vec2_init(iResolution.y));
#else
    vec2 p = vec2_div(vec2_sub(vec2_mul(vec2_init(2.0), fragCoord), iResolution.xy), vec2_init(iResolution.y));
#endif

            // create view ray
            vec3 rd = vec3_norm(vec3_add(vec3_add(vec3_mul(vec3_init(p.x), uu), vec3_mul(vec3_init(p.y), vv)), vec3_mul(vec3_init(2.0), ww)));

            // raymarch
            const float tmax = 5.0;
            float t = 0.0;
            for (int i = 0; i < 256; i++)
            {
                vec3 pos = vec3_add(ro, vec3_mul(vec3_init(t), rd));
                float h = sdgMap(pos).x;
                // h = max(h,pos.z); // use to see interior gradient
                if (h < 0.0001 || t > tmax)
                    break;
                t += h;
            }

            // shading/lighting
            vec3 col = {0};
            if (t < tmax)
            {
                vec3 pos = vec3_add(ro, vec3_mul(vec3_init(t), rd));
                vec3 nor = sdgMap(pos).yzw;

// numerical normal for comparison (https://iquilezles.org/articles/normalsSDF)
#if 0
                const vec2 e = vec2_make(1, -1);
                const float eps = 0.0002;
                vec3 exyy = vec3_mul(VECTOR_GET(e, x, y, y), vec3_init(sdgMap(vec3_add(pos, vec3_mul(VECTOR_GET(e, x, y, y), vec3_init(eps)))).x));
                vec3 eyyx = vec3_mul(VECTOR_GET(e, y, y, x), vec3_init(sdgMap(vec3_add(pos, vec3_mul(VECTOR_GET(e, y, y, x), vec3_init(eps)))).x));
                vec3 eyxy = vec3_mul(VECTOR_GET(e, y, x, y), vec3_init(sdgMap(vec3_add(pos, vec3_mul(VECTOR_GET(e, y, x, y), vec3_init(eps)))).x));
                vec3 exxx = vec3_mul(VECTOR_GET(e, x, x, x), vec3_init(sdgMap(vec3_add(pos, vec3_mul(VECTOR_GET(e, x, x, x), vec3_init(eps)))).x));
                nor = vec3_norm(vec3_add(vec3_add(vec3_add(exyy, eyyx), eyxy), exxx));
#endif

                float dif = vec_clamp(vec3_dot(nor, vec3_init(0.57703)), 0.0, 1.0);
                float amb = 0.5 + 0.5 * vec3_dot(nor, vec3_make(0.0, 1.0, 0.0));
                col = vec3_add(vec3_mul(vec3_make(0.2, 0.3, 0.4), vec3_init(amb)), vec3_mul(vec3_make(0.85, 0.75, 0.65), vec3_init(dif)));
                vec3 part = vec3_add(vec3_init(0.5), vec3_mul(vec3_init(0.5), nor));
                col = vec3_mul(col, vec3_mul(part, part));
            }

            // gamma (yes, before accumulation even though light accum is linear)
            col = vec3_sqrt(col);
            tot = vec3_add(tot, col);
#if AA > 1
        }
    tot = vec3_div(tot, vec3_init((float)(AA * AA)));
#endif

    return vec4_make(tot.x, tot.y, tot.z, 1.0);
}
//------------------------------------------------------------------
vec4 plasmaImage(vec2 fragCoord)
{
    // https://x.com/XorDev/status/1894123951401378051
    // GLSL Shader:
    // vec2 p=(FC.xy*2.-r)/r.y,l,i,v=p*(l+=4.-4.*abs(.7-dot(p,p)));for(;i.y++<8.;o+=(sin(v.xyyx)+1.)*abs(v.x-v.y))v+=cos(v.yx*i.y+i+t)/i.y+.7;o=tanh(5.*exp(l.x-4.-p.y*vec4(-1,1,2,0))/o);

    // vec2 p=(FC.xy*2.-r)/r.y,l,i,v=p*(l+=4.-4.*abs(.7-dot(p,p)));
    vec4 o = {0};
    vec2 FC = fragCoord;
    vec2 r = VECTOR_GET(iResolution, x, y);
    vec2 p = vec2_div(vec2_sub(vec2_mul(FC, vec2_init(2.0f)), r), vec2_init(r.y));
    vec2 l = {0};
    vec2 i = {0};
    l = vec2_add(l, vec2_init(4.0f - 4.0f * vec_abs(0.7f - vec2_dot(p, p))));
    vec2 v = vec2_mul(p, l);
    // for(;i.y++<8.;o+=(sin(v.xyyx)+1.)*abs(v.x-v.y))
    for (; i.y++ < 8.0f;
         o = vec4_add(o, vec4_mul(vec4_add(vec4_sin(VECTOR_GET(v, x, y, y, x)), vec4_init(1.0f)), vec4_init(vec_abs(v.x - v.y)))))
    {
        // v += cos(v.yx*i.y + i + t) / i.y + .7;
        vec2 cosVal = vec2_cos(vec2_add(vec2_add(vec2_mul(VECTOR_GET(v, y, x), vec2_init(i.y)), i), vec2_init(iTime)));
        v = vec2_add(v, vec2_add(vec2_div(cosVal, vec2_init(i.y)), vec2_init(.7f)));
    }

    float vv = l.x - 4.;
    // o = tanh(5. * exp(l.x - 4. - p.y * vec4(-1,1,2,0)) / o);
    vec4 ex = vec4_exp(vec4_sub(vec4_init(vv), vec4_mul(vec4_init(p.y), vec4_make(-1, 1, 2, 0))));
    o = vec4_tanh(vec4_div(vec4_mul(vec4_init(5.), ex), o));
    return o;
}
vec4 waterShader(vec2 fragCoord)
{
    // https://x.com/qNemo/status/2081338701532004504
    // @XorDev GLSL Shader:
    // for(float z,d,i;i++<5e1;z+=d,o+=(.9+sin(i*.1-vec4(6,1,2,0)))/d/d/z+d*z/vec4(4,2,1,0)){vec3 p=z*normalize(FC.rgb*2.-r.xyx);for(d=0.;d++<9.;)p+=.4*sin(p.yzx*d-z+t+i)/d+.5;d=length(vec4(abs(p.y+p.z*.5),sin(p-z)/7.))/(4.+z*z/1e2);}o=tanh(o/2e3);

    vec4 o = {0};
    vec2 FC = fragCoord;
    vec2 r = VECTOR_GET(iResolution, x, y);

    // z, d, i sin inicializador en GLSL golfeado => se asumen 0.0
    float z = 0.0f;
    float d = 0.0f;
    float i = 0.0f;

    // for(float z,d,i; i++ < 5e1; z += d, o += (.9+sin(i*.1-vec4(6,1,2,0)))/d/d/z + d*z/vec4(4,2,1,0))
    while (i++ < 5e1)
    {
        // vec3 p = z * normalize(FC.rgb*2. - r.xyx);
        vec3 fc3 = vec3_make(FC.x, FC.y, 0.0f);
        vec3 r3 = vec3_make(r.x, r.y, r.x);
        vec3 p = vec3_mul(vec3_norm(vec3_sub(vec3_mul(fc3, vec3_init(2.0f)), r3)), vec3_init(z));

        // for(d = 0.; d++ < 9.;) p += .4 * sin(p.yzx*d - z + t + i)/d + .5;
        d = 0.0f;
        while (d++ < 9.0f)
        {
            vec3 pyzx = VECTOR_GET(p, y, z, x);
            vec3 arg = vec3_add(vec3_add(vec3_sub(vec3_mul(pyzx, vec3_init(d)), vec3_init(z)), vec3_init(iTime)), vec3_init(i));
            vec3 term = vec3_add(vec3_div(vec3_mul(vec3_sin(arg), vec3_init(0.4f)), vec3_init(d)), vec3_init(0.5f));
            p = vec3_add(p, term);
        }

        // d = length(vec4(abs(p.y+p.z*.5), sin(p-z)/7.)) / (4. + z*z/1e2);
        float comp0 = vec_abs(p.y + p.z * 0.5f);
        vec3 sinpz = vec3_div(vec3_sin(vec3_sub(p, vec3_init(z))), vec3_init(7.0f));
        vec4 lv = vec4_make(comp0, sinpz.x, sinpz.y, sinpz.z);
        d = vec4_len(lv) / (4.0f + z * z / 100.0f);

        // step: z += d, o += (.9+sin(i*.1-vec4(6,1,2,0)))/d/d/z + d*z/vec4(4,2,1,0)
        z += d;
        vec4 sinTerm = vec4_add(vec4_init(0.9f), vec4_sin(vec4_sub(vec4_init(i * 0.1f), vec4_make(6.0f, 1.0f, 2.0f, 0.0f))));
        vec4 term1 = vec4_div(vec4_div(vec4_div(sinTerm, vec4_init(d)), vec4_init(d)), vec4_init(z));
        vec4 term2 = vec4_div(vec4_init(d * z), vec4_make(4.0f, 2.0f, 1.0f, 0.0f));
        o = vec4_add(o, vec4_add(term1, term2));
    }

    // o = tanh(o / 2e3);
    o = vec4_tanh(vec4_div(o, vec4_init(2000.0f)));
    return o;
}

vec4 kaleidoscopeImage(vec2 fragCoord)
{
    // https://twigl.app/
    // GLSL
    // void main(){vec2 r=resolution,p=(gl_FragCoord.xy*2.-r)/min(r.x,r.y)-mouse;for(int i=0;i<8;++i){p.xy=abs(p)/dot(p,p)-vec2(.9+cos(time*.2)*.4);}gl_FragColor=vec4(p.xxy,1);}

    vec2 r = VECTOR_GET(iResolution, x, y);
    vec2 p = vec2_div(vec2_sub(vec2_mul(fragCoord, vec2_init(2.)), r), vec2_init(vec_min(r.x, r.y)));
    for (int i = 0; i < 8; ++i)
    {
        p = vec2_sub(vec2_div(vec2_abs(p), vec2_init(vec2_dot(p, p))), vec2_init(.9 + vec_cos(iTime * .2) * .4));
    }
    return vec4_make(p.x, p.x, p.y, 1);
}

int main(void)
{
    int w = 16 * 40; // 64
    int h = 9 * 40;
    int frames = 5;

    iResolution = vec3_make((float)w, (float)h, 1.0f);
    char buff[512];
    for (int f = 0; f < frames; ++f)
    {
        iTime = 5.0f + (float)f / frames;
        snprintf(buff, sizeof(buff), "out/output-%02d.ppm", f);
        const char *file_path = buff;
        FILE *fp = fopen(file_path, "wb");
        fprintf(fp, "P6\n");
        fprintf(fp, "%d %d\n", w, h);
        fprintf(fp, "255\n");
        for (int y = 0; y < h; y++)
        {
            for (int x = 0; x < w; x++)
            {
                vec2 fragCoord = vec2_make(x, h - y);
#if 0
                vec4 color = plasmaImage(fragCoord);
#elif 0
                vec4 color = waterShader(fragCoord);
#elif 0
                vec4 color = kaleidoscopeImage(fragCoord);
#elif 1
                vec4 color = linkImage(fragCoord);
#else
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