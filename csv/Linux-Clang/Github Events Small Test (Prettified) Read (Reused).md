
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3091.24 | 0.29682 | 808.277ms | 2158 | 4890 | 19095.7 | 665.763 | 0.49679 | 1.72879 | 5.79286 | 1.0607 | 0.000467467 | 7.39153e-05 | 1.08978e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2518.14 | 0.250606 | 830.898ms | 2158 | 4890 | 20513.3 | 817.282 | 0.185021 | 2.08727 | 7.64886 | 1.13116 | 0.000472963 | 0.000112958 | 2.55861e-05 | 2(Loss) | true |
| Glaze | 2340.44 | 0.254519 | 831.96ms | 2158 | 1280 | 6411.51 | 879.334 | 0.0444031 | 2.24819 | 8.65477 | 1.595 | 0.000466288 | 9.81088e-05 | 2.78759e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1887.7 | 0.202996 | 859.362ms | 2158 | 4890 | 23950.7 | 1090.23 | 0.398032 | 2.76858 | 8.97451 | 1.3684 | 0.00113915 | 0.000101112 | 2.61546e-05 | 4(Loss) | true |
