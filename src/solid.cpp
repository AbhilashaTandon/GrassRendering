#include "solid.h"

void Solid::rotate_x(float angle)
{
	// TODO: add this method
}

void Solid::rotate_y(float angle)
{
	// TODO: add this method
}

void Solid::rotate_z(float angle)
{
	// TODO: add this method
}

void Solid::scale(glm::vec3 size)
{
	for (int i = 0; i < points.size(); i++)
	{
		points[i] = (points[i] - center) * size + center;
	}
}

void Solid::translate(glm::vec3 delta)
{
	for (int i = 0; i < points.size(); i++)
	{
		points[i] += delta;
	}
	center += delta;
}

void Solid::MakeSphere(float radius, unsigned int num_lat, unsigned int num_long)
{
	// SET VERTICES

	// north pole
	glm::vec3 current_vec = glm::vec3(0, 0, radius);

	points.push_back(center - current_vec);
	normals.push_back(current_vec / radius);
	// current vec is distance to center, we normalize it to get normal vector

	for (float j = 1; j < num_lat; j += 1)
	{ // excludes north and south poles
		for (float i = 0; i < num_long; i += 1)
		{
			// does rings at each latitude line down the sphere

			// math convention for spherical coordinates
			float phi = i * tau / (num_long);
			float theta = j * tau / (2 * num_lat);

			// temp variables to add to vec3
			float x_coord = radius * std::sin(theta) * std::cos(phi);
			float y_coord = radius * std::sin(theta) * std::sin(phi);
			float z_coord = radius * std::cos(theta);

			current_vec = glm::vec3(x_coord, y_coord, z_coord);

			points.push_back(center - current_vec);

			normals.push_back(current_vec / radius); // current vec is distance to center, we normalize it to get normal vector
		}
	}

	// south pole
	current_vec = glm::vec3(0, 0, -radius);

	points.push_back(center - current_vec);
	normals.push_back(current_vec / radius);

	// SET INDICES

	for (unsigned int i = 0; i < num_long; i++)
	{

		indices.push_back(1 + i);
		indices.push_back(0); // north pole
		indices.push_back(1 + ((i + 1) % num_long));
		// adds triangle from north pole to first set of points
	}

	for (unsigned int j = 0; j < num_lat - 2; j++)
	{
		// add 2 triangles for each tile
		for (unsigned int i = 0; i < num_long; i += 1)
		{

			// next point on latitude circle

			unsigned int next_point = (i + 1) % num_long; // use modulus to wraparound

			indices.push_back(1 + j * num_long + i);
			indices.push_back(1 + (j + 1) * num_long + i);	  // down 1
			indices.push_back(1 + j * num_long + next_point); // right 1

			indices.push_back(1 + (j + 1) * num_long + next_point);
			indices.push_back(1 + (j + 1) * num_long + i);	  // down 1
			indices.push_back(1 + j * num_long + next_point); // right 1
		}
	}

	for (unsigned int i = 0; i < num_long; i++)
	{
		indices.push_back(1 + (num_lat - 2) * num_long + i);				  // last circle
		indices.push_back(1 + (num_lat - 2) * num_long + (i + 1) % num_long); // last circle next point
		indices.push_back((num_lat - 1) * (num_long) + 1);
		// adds triangle from north pole to first set of points
	}
}

void Solid::MakeCylinder(float radius, float height, unsigned int num_sides)
{
	// SET VERTICES

	// north pole
	glm::vec3 north_pole = glm::vec3(0, height / 2, 0);
	glm::vec3 current_vec = north_pole;

	points.push_back(center - current_vec);
	normals.push_back(current_vec / (height / 2));
	// current vec is distance to center, we normalize it to get normal vector

	float dist_to_center = sqrt(radius * radius + height * height / 4); // pythagorean theorem
	// distance from top and bottom edge to center

	for (unsigned int i = 0; i < num_sides; i++)
	{ // adds perimeter of top plane
		float angle = i * tau / num_sides;
		current_vec = north_pole + glm::vec3(glm::cos(angle), 0, glm::sin(angle)) * radius;
		points.push_back(center - current_vec);
		normals.push_back(current_vec / dist_to_center);
	}

	glm::vec3 south_pole = glm::vec3(0, -height / 2, 0);

	points.push_back(center - south_pole);
	normals.push_back(south_pole / (height / 2));

	for (unsigned int i = 0; i < num_sides; i++)
	{ // adds perimeter of top plane
		float angle = i * tau / num_sides;
		current_vec = south_pole + glm::vec3(glm::cos(angle), 0, glm::sin(angle)) * radius;
		points.push_back(center - current_vec);
		normals.push_back(current_vec / dist_to_center);
	}

	// SET INDICES

	for (unsigned int i = 0; i < num_sides; i++)
	{
		indices.push_back(1 + i);
		indices.push_back(0); // north pole
		indices.push_back(1 + ((i + 1) % num_sides));
		// adds top face
	}

	for (unsigned int i = 0; i < num_sides; i++)
	{
		indices.push_back(2 + i + num_sides);
		indices.push_back(1 + num_sides); // south pole
		indices.push_back(2 + ((i + 1) % num_sides) + num_sides);
		// adds bottom face

		// these indices of these points are 1 + num_sides more than the top face
	}

	for (unsigned int i = 0; i < num_sides; i++)
	{
		indices.push_back(1 + i);
		indices.push_back(1 + ((i + 1) % num_sides));
		indices.push_back(2 + i + num_sides);

		// top triangle

		indices.push_back(1 + ((i + 1) % num_sides));
		indices.push_back(2 + i + num_sides);
		indices.push_back(2 + ((i + 1) % num_sides) + num_sides);
	}
}

void Solid::MakeSurface(unsigned int num_tiles_width, unsigned int num_tiles_depth, float width, float depth)
{
	for (int i = 0; i < num_tiles_width; i++)
	{
		for (int j = 0; j < num_tiles_depth; j++)
		{
			float x_coord = center.x - width / 2 + width / num_tiles_width * i;
			float z_coord = center.z - depth / 2 + depth / num_tiles_depth * j;

			points.push_back(glm::vec3(x_coord, 0, z_coord));

			normals.push_back(glm::vec3(0., 1., 0.));
		}
	}

	for (int i = 0; i < num_tiles_width - 1; i++)
	{
		for (int j = 0; j < num_tiles_depth - 1; j++)
		{
			// triangle 1
			indices.push_back(i * num_tiles_width + j);
			indices.push_back((i + 1) * num_tiles_width + j);
			indices.push_back(i * num_tiles_width + j + 1);

			// triangle 2
			indices.push_back((i + 1) * num_tiles_width + j + 1);
			indices.push_back((i + 1) * num_tiles_width + j);
			indices.push_back(i * num_tiles_width + j + 1);
		}
	}
}

void Solid::MakeCuboid(float height, float width, float depth)
{
	for (int i = -1; i < 2; i += 2)
	{
		for (int j = -1; j < 2; j += 2)
		{
			for (int k = -1; k < 2; k += 2)
			{

				glm::vec3 pos = glm::vec3(i * width, j * height, k * depth);

				points.push_back(pos); // vertices, +-width +-height +-depth

				normals.push_back(glm::normalize(pos));
			}
		}
	}

	unsigned int indices_arr[36] = {
		0,
		1,
		2,
		1,
		2,
		3,

		0,
		1,
		4,
		1,
		4,
		5,

		0,
		2,
		4,
		0,
		4,
		6,

		4,
		5,
		6,
		5,
		6,
		7,

		2,
		3,
		6,
		3,
		6,
		7,

		1,
		3,
		5,
		3,
		5,
		7,
	};

	for (unsigned int i = 0; i < 36; i++)
	{
		indices.push_back(indices_arr[i]);
	}
}

Solid::Solid(Solid a, Solid b)
{
	this->center = (a.center + b.center) * .5f;

	this->points = std::vector<glm::vec3>();
	this->indices = std::vector<unsigned int>();
	this->normals = std::vector<glm::vec3>();

	// TODO: there's a better way to do this

	for (glm::vec3 a_point : a.points)
	{
		this->points.push_back(a_point);
	}

	for (glm::vec3 b_point : b.points)
	{
		this->points.push_back(b_point);
	}

	for (unsigned int a_index : a.indices)
	{
		this->indices.push_back(a_index);
	}

	for (unsigned int b_index : b.indices)
	{
		this->indices.push_back(b_index);
	}

	for (glm::vec3 a_normal : a.normals)
	{
		this->normals.push_back(a_normal);
	}

	for (glm::vec3 b_normal : b.normals)
	{
		this->normals.push_back(b_normal);
	}
}

void Solid::render(const Shader s, bool use_normals) const
{
	s.apply();
	// TODO: add system to send normals to gpu
	unsigned int vao;
	GLCheckError(glGenVertexArrays(1, &vao));
	GLCheckError(glBindVertexArray(vao));

	std::vector<float> vertices{};

	for (auto point : points)
	{
		vertices.push_back(point.x);
		vertices.push_back(point.y);
		vertices.push_back(point.z);
	}

	VertexBuffer vb(vertices.data(), vertices.size() * sizeof(vertices[0]));

	GLCheckError(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0));
	GLCheckError(glEnableVertexAttribArray(0));

	IndexBuffer ib = IndexBuffer(indices.data(), indices.size());

	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
}
