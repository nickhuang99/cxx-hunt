static constexpr int rolling_sum[4]{
    0,
    rolling_sum[0] + 1,
    rolling_sum[1] + 2,
    rolling_sum[2] + 3
};