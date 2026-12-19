#ifndef _MEPHISTO_MODEL_FORMATS_OBJ_H_INCLUDED
#define _MEPHISTO_MODEL_FORMATS_OBJ_H_INCLUDED

/**
The following keywords may be included in an OBJ file. 
In this list, keywords are arranged by data type, and each is followed by a brief description.

Vertex data:

    v 	Geometric vertices -> Supported
    vt 	Texture vertices -> Supported
    vn 	Vertex normals -> Supported
    vp 	Parameter space vertices

Free-form curve/surface attributes:

    deg 	Degree
    bmat 	Basis matrix
    step 	Step size
    cstype 	Curve or surface type

Elements:

    p 	Point
    l 	Line
    f 	Face -> Supported
    curv 	Curve
    curv2 	2D curve
    surf 	Surface

Free-form curve/surface body statements:

    parm 	Parameter values
    trim 	Outer trimming loop
    hole 	Inner trimming loop
    scrv 	Special curve
    sp 	Special point
    end 	End statement

Connectivity between free-form surfaces:

    con 	Connect

Grouping:

    g 	Group name
    s 	Smoothing group
    mg 	Merging group
    o 	Object name

Display/render attributes:

    bevel 	Bevel interpolation
    c_interp 	Color interpolation
    d_interp 	Dissolve interpolation
    lod 	Level of detail
    usemtl 	Material name
    mtllib 	Material library
    shadow_obj 	Shadow casting
    trace_obj 	Ray tracing
    ctech 	Curve approximation technique
    stech 	Surface approximation technique
*/
#endif
