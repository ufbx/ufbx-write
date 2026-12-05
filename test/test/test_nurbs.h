#undef UFBXWT_TEST_GROUP
#define UFBXWT_TEST_GROUP "nurbs"

UFBXWT_SCENE_TEST(nurbs_curve_simple)
#if UFBXWT_IMPL
{
	ufbxw_node node = ufbxwt_create_node(scene, "Curve");
	ufbxw_nurbs_curve curve = ufbxw_create_nurbs_curve(scene, node);

	ufbxw_vec4 points[] = {
		{ -1.0f, 0.0f, 0.0f, 1.0f },
		{ 0.0f, 1.0f, 0.0f, 1.0f },
		{ 1.0f, 0.0f, 1.0f, 1.0f },
	};
	ufbxw_real knots[] = { 0, 0, 0, 1, 1, 1 };

	ufbxw_nurbs_curve_set_basis(scene, curve, UFBXW_NURBS_TOPOLOGY_OPEN, 3, ufbxw_view_real_array(scene, knots, ufbxwt_arraycount(knots)));
	ufbxw_nurbs_curve_set_control_points(scene, curve, ufbxw_view_vec4_array(scene, points, ufbxwt_arraycount(points)));
}
#endif

UFBXWT_SCENE_CHECK(nurbs_curve_simple)
#if UFBXWT_IMPL
{
	ufbx_node *node = ufbx_find_node(scene, "Curve");
	ufbxwt_assert(node);

	ufbx_nurbs_curve *curve = ufbx_as_nurbs_curve(node->attrib);
	ufbxwt_assert(curve);
}
#endif

UFBXWT_SCENE_TEST(nurbs_surface_simple)
#if UFBXWT_IMPL
{
	ufbxw_node node = ufbxwt_create_node(scene, "Surface");
	ufbxw_nurbs_surface surface = ufbxw_create_nurbs_surface(scene, node);
	ufbxw_material material = ufbxw_create_material(scene, UFBXW_MATERIAL_FBX_LAMBERT);

	ufbxw_vec4 points[] = {
		{ -1.0f, 0.0f, -1.0f, 1.0f },
		{ 0.0f, -1.0f, -1.0f, 1.0f },
		{ +1.0f, 0.0f, -1.0f, 1.0f },
		{ -1.0f, 1.0f, 0.0f, 1.0f },
		{ 0.0f, 2.0f, 0.0f, 1.0f },
		{ +1.0f, 1.0f, 0.0f, 1.0f },
		{ -1.0f, 0.0f, 1.0f, 1.0f },
		{ 0.0f, -1.0f, 1.0f, 1.0f },
		{ +1.0f, 0.0f, 1.0f, 1.0f },
	};
	ufbxw_real knots[] = { 0, 0, 0, 1, 1, 1 };

	ufbxw_node_set_material(scene, node, 0, material);

	ufbxw_nurbs_surface_set_basis_u(scene, surface, UFBXW_NURBS_TOPOLOGY_OPEN, 3, ufbxw_view_real_array(scene, knots, ufbxwt_arraycount(knots)));
	ufbxw_nurbs_surface_set_basis_v(scene, surface, UFBXW_NURBS_TOPOLOGY_OPEN, 3, ufbxw_view_real_array(scene, knots, ufbxwt_arraycount(knots)));
	ufbxw_nurbs_surface_set_control_points(scene, surface, 3, 3, ufbxw_view_vec4_array(scene, points, ufbxwt_arraycount(points)));
	ufbxw_nurbs_surface_set_single_material(scene, surface, 0);
}
#endif

UFBXWT_SCENE_CHECK(nurbs_surface_simple)
#if UFBXWT_IMPL
{
	ufbx_node *node = ufbx_find_node(scene, "Surface");
	ufbxwt_assert(node);

	ufbx_nurbs_surface *surface = ufbx_as_nurbs_surface(node->attrib);
	ufbxwt_assert(surface);
}
#endif
