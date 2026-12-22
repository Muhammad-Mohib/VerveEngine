#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace RigMath
{
	//Extract Rotation from matrix
	inline glm::mat3 RotationOf(const glm::mat4& m)
	{
		return glm::mat3(glm::normalize(glm::vec3(m[0])), glm::normalize(glm::vec3(m[1])), glm::normalize(glm::vec3(m[2])));
	}

	inline glm::vec3 PositionOf(const glm::mat4& m)
	{
		return glm::vec3(m[3]);
	}

	inline glm::mat4 LocalMatrix(const glm::vec3& t, const glm::quat& r, const glm::vec3& s)
	{
		return glm::translate(glm::mat4(1.0f), t) * glm::mat4_cast(r) * glm::scale(glm::mat4(1.0f), s);
	}

	inline glm::quat FromTo(glm::vec3 a, glm::vec3 b)
	{
		a = glm::normalize(a);
		b = glm::normalize(b);

		const float d = glm::dot(a, b);

		if (d > 0.999999f)
		{
			return glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
		}

		if (d < -0.999999f)
		{
			glm::vec3 axis = glm::cross(a, glm::vec3(1.0f, 0.0f, 0.0f));

			if (glm::dot(axis, axis) < 1e-4f)
			{
				axis = glm::cross(a, glm::vec3(0.0f, 1.0f, 0.0f));
			}

			return glm::angleAxis(glm::pi<float>(), glm::normalize(axis));
		}

		return glm::angleAxis(std::acos(d), glm::normalize(glm::cross(a, b)));
	}
}