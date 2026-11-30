
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2171.23 | 0.218081 | 9784.47ms | 7351818 | 80 | 3.96739e+09 | 3.22916e+06 | 0.815681 | 1.14009 | 1(Win) | true |
| Jsonifier (two-stage) | 2143.85 | 0.187621 | 9555.83ms | 7351818 | 40 | 1.50599e+09 | 3.2704e+06 | 1.05903 | 1.15466 | 2(Loss) | true |
| simdjson (ondemand) | 1857.87 | 0.170542 | 5587.03ms | 7351818 | 30 | 1.24264e+09 | 3.7738e+06 | 1.98899 | 1.33242 | 3(Loss) | true |
| Glaze | 1776.65 | 0.321193 | 5977.25ms | 7351818 | 30 | 4.81993e+09 | 3.94634e+06 | 0.270163 | 1.39318 | 4(Loss) | true |
