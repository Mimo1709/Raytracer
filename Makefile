##
## EPITECH PROJECT, 2026
## G-OOP-400-MAR-4-1-raytracer-1
## File description:
## Makefile
##

NAME    = raytracer
CXX     = g++

CXXFLAGS      = -Wall -Wextra -std=c++20 -Iinclude -Iinclude/RayTracer -Iinclude/Math -Ilights/include -O3
CXXFLAGS_MAIN = $(CXXFLAGS) -Werror
PLUGIN_FLAGS  = $(CXXFLAGS) -fPIC -shared

LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio -lsfml-network -ldl -rdynamic

SRC = \
	main.cpp \
	src/Math/Point3D.cpp \
	src/Math/Rectangle3D.cpp \
	src/Math/Vector3D.cpp \
	src/RayTracer/Camera.cpp \
	src/RayTracer/Colors.cpp \
	src/RayTracer/Core.cpp \
	src/RayTracer/SFMLDisplay.cpp \
	src/RayTracer/Lighting.cpp \
	src/RayTracer/PrimitiveFactory.cpp \
	src/RayTracer/LightFactory.cpp \
	src/RayTracer/Ray.cpp \
	src/RayTracer/Renderer.cpp \
	src/RayTracer/AmbientOcclusion.cpp \
	src/RayTracer/ShadowCaster.cpp \
	src/RayTracer/Scene.cpp \
	src/RayTracer/SceneParser.cpp \
	src/RayTracer/TextureFactory.cpp \
	src/RayTracer/OBJLoader.cpp \
	src/RayTracer/ImageTexture.cpp \
	src/RayTracer/FileWatcher.cpp \
	src/RayTracer/AABB.cpp \
	src/RayTracer/BVH.cpp \
	lights/AmbientLight/AmbientLight.cpp \
	lights/DirectionalLight/DirectionalLight.cpp \
	lights/PointLight/PointLight.cpp \
	textures/ChessboardTexture.cpp \
	textures/ReflectionTexture.cpp \

OBJ = $(SRC:.cpp=.o)

PRIM_DIR = plugins/Primitives
MAT_DIR  = plugins/Materials
LIGHT_DIR= plugins/Lights

PLUGINS = \
	$(PRIM_DIR)/libsphere.so \
	$(PRIM_DIR)/libplane.so \
	$(PRIM_DIR)/libcone.so \
	$(PRIM_DIR)/libcylinder.so \
	$(PRIM_DIR)/libtriangle.so \
	$(PRIM_DIR)/libtorus.so \
	$(PRIM_DIR)/libtanglecube.so \
	$(PRIM_DIR)/libmandelbulb.so \
	$(LIGHT_DIR)/libambient.so \
	$(LIGHT_DIR)/libdirectional.so \
	$(LIGHT_DIR)/libpoint.so

all: $(PLUGINS) $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(OBJ) -o $(NAME) $(LDFLAGS)

# Primitives -> plugins/Primitives
$(PRIM_DIR)/libsphere.so: plugins/sphere/Sphere.cpp plugins/sphere/entrypoint.cpp
	mkdir -p $(PRIM_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Iplugins/sphere \
		plugins/sphere/Sphere.cpp plugins/sphere/entrypoint.cpp -o $@

$(PRIM_DIR)/libplane.so: plugins/plane/Plane.cpp plugins/plane/entrypoint.cpp
	mkdir -p $(PRIM_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Iplugins/plane \
		plugins/plane/Plane.cpp plugins/plane/entrypoint.cpp -o $@

$(PRIM_DIR)/libcone.so: plugins/cone/Cone.cpp plugins/cone/entrypoint.cpp
	mkdir -p $(PRIM_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Iplugins/cone \
		plugins/cone/Cone.cpp plugins/cone/entrypoint.cpp -o $@

$(PRIM_DIR)/libcylinder.so: plugins/cylinder/Cylinder.cpp plugins/cylinder/entrypoint.cpp
	mkdir -p $(PRIM_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Iplugins/cylinder \
		plugins/cylinder/Cylinder.cpp plugins/cylinder/entrypoint.cpp -o $@

$(PRIM_DIR)/libtriangle.so: plugins/triangle/Triangle.cpp plugins/triangle/entrypoint.cpp
	mkdir -p $(PRIM_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Iplugins/triangle \
		plugins/triangle/Triangle.cpp plugins/triangle/entrypoint.cpp -o $@

$(PRIM_DIR)/libtorus.so: plugins/torus/Torus.cpp plugins/torus/entrypoint.cpp
	mkdir -p $(PRIM_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Iplugins/torus \
		plugins/torus/Torus.cpp plugins/torus/entrypoint.cpp -o $@

$(PRIM_DIR)/libtanglecube.so: plugins/tanglecube/Tanglecube.cpp plugins/tanglecube/entrypoint.cpp
	mkdir -p $(PRIM_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Iplugins/tanglecube \
		plugins/tanglecube/Tanglecube.cpp plugins/tanglecube/entrypoint.cpp -o $@

$(PRIM_DIR)/libmandelbulb.so: plugins/mandelbulb/Mandelbulb.cpp plugins/mandelbulb/entrypoint.cpp
	mkdir -p $(PRIM_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Iplugins/mandelbulb \
		plugins/mandelbulb/Mandelbulb.cpp plugins/mandelbulb/entrypoint.cpp -o $@

# Lights -> plugins/Lights
$(LIGHT_DIR)/libambient.so: lights/AmbientLight/AmbientLight.cpp lights/AmbientLight/entrypoint.cpp
	mkdir -p $(LIGHT_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Ilights/AmbientLight \
		lights/AmbientLight/AmbientLight.cpp lights/AmbientLight/entrypoint.cpp -o $@

$(LIGHT_DIR)/libdirectional.so: lights/DirectionalLight/DirectionalLight.cpp lights/DirectionalLight/entrypoint.cpp
	mkdir -p $(LIGHT_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Ilights/DirectionalLight \
		lights/DirectionalLight/DirectionalLight.cpp lights/DirectionalLight/entrypoint.cpp -o $@

$(LIGHT_DIR)/libpoint.so: lights/PointLight/PointLight.cpp lights/PointLight/entrypoint.cpp
	mkdir -p $(LIGHT_DIR)
	$(CXX) $(PLUGIN_FLAGS) -Ilights/PointLight \
		lights/PointLight/PointLight.cpp lights/PointLight/entrypoint.cpp -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS_MAIN) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME) $(PLUGINS)

re: fclean all

.PHONY: all clean fclean re