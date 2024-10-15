// namespace cpid::mpl
// {
//     namespace views
//     {
//         namespace details
//         {
//             struct accumulateT
//             {
//                 template <typename _TensorLike, typename _BinaryOp, typename I>
//                 inline static constexpr auto result(const _TensorLike&t, const I &initial)
//                 {
//                 }
//             };

//         } // namespace details

//         template <typename _TensorLike, typename _BinaryOp, typename I>
//         class accumulate
//         {
//         public:
//             using value_type = decltype(std::declval<_BinaryOp>()(std::declval<value_type_t<_TensorLike>>(), std::declval<value_type_t<_TensorLike>>()));
//             using shape = dimension_t<_TensorLike>;

//             constexpr explicit accumulate(const _TensorLike &t, const I &initial) : _oprand{t}, _initial{initial}
//             {
//             }

//             /// @brief Get a coordinate
//             /// @tparam K coordinate to get
//             /// @return the coordinate
//             template <t_dimension K>
//             constexpr value_type get() const
//             {
//                 return _op(cpie::mpl::get<K>(_oprand));
//             }

//             /// @brief Get a coordinate
//             /// @tparam K coordinate to get
//             /// @return the coordinate
//             template <t_dimension... K>
//                 requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
//             constexpr value_type get() const
//             {
//                 return _op(cpie::mpl::get<K...>(_oprand));
//             }

//         private:
//             _BinaryOp _op{};
//             const I &_initial;
//             const _TensorLike &_oprand;
//         };
//     } // namespace views

//     template <typename _BinaryOp, typename _TensorLike>
//     constexpr auto acc(const _TensorLike &t);

//     namespace traits
//     {
//         using namespace views;

//         template <typename _TensorLike, typename _BinaryOp, t_dimension... K>
//         struct access<accumulate<_TensorLike, _BinaryOp>, K...>
//         {
//         }
//     } // namespace traits
// } // namespace cpid::mpl