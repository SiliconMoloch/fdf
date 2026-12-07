#include "fdf.h"
#include "projections.h"

t_vect2 isometric_projection(t_context context, uint64_t grid[2], uint64_t point_position)
{
    t_vect2     p;
    const float x = (float)grid[X];
    const float y = (float)grid[Y];
    const float z = context.map.points[point_position].altitude * context.z_axis_scale;

    p.x = (x - y) * cosf(ISO_ANGLE);
    p.y = (-x - y) * sinf(ISO_ANGLE) + z;
    return (p);
}

t_vect2 oblique_cabinet_projection(t_context context, uint64_t grid[2], uint64_t point_position)
{
    t_vect2     p;
    const float x = (float)grid[X];
    const float y = (float)grid[Y];
    const float z = context.map.points[point_position].altitude * (context.z_axis_scale / 2);

    p.x = x + z * cosf(OBLIQUE_ANGLE);
    p.y = -y + z * sinf(OBLIQUE_ANGLE);
    return (p);
}

t_vect2 oblique_cavalier_projection(t_context context, uint64_t grid[2], uint64_t point_position)
{
    t_vect2     p;
    const float x = (float)grid[X];
    const float y = (float)grid[Y];
    const float z = context.map.points[point_position].altitude * context.z_axis_scale;

    p.x = x + z * cosf(OBLIQUE_ANGLE);
    p.y = -y + z * sinf(OBLIQUE_ANGLE);
    return (p);
}

t_vect2	spherical_projection(t_context context, uint64_t grid[2], uint64_t point_position)
{
		float	base_radius;
		float	radius;
		float	theta = 0.0f;
		float	phi = M_PI / 2.0f;

		base_radius =
				context.map.width > context.map.height ? 
						context.map.height : context.map.width;
		base_radius *= 0.5f;

		if (context.map.width > 1)
				theta = (float)grid[X] / (float)(context.map.width - 1) * 2.0f * M_PI;
		if (context.map.height > 1)
				phi = (float)grid[Y] / (float)(context.map.height - 1) * M_PI;

		radius = base_radius + context.map.points[point_position].altitude * context.z_axis_scale;


		t_vect2 p;

		p.x = radius * sinf(phi) * cosf(theta);
		p.y = -1 * radius * cosf(phi);
		return (p);
}
