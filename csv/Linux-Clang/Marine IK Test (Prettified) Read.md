
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2482.93 | 0.103874 | 8797.39ms | 7351818 | 40 | 3.4414e+08 | 2.82378e+06 | 0.0668547 | 2.02412 | 8.56569 | 1.55072 | 0.0102747 | 0.0568531 | 0.00310157 | 1(Win) | true |
| simdjson (ondemand) | 2171.55 | 0.0801852 | 10051.8ms | 7351818 | 160 | 1.0724e+09 | 3.22868e+06 | 0.134164 | 2.31758 | 10.0992 | 1.60819 | 0.0097367 | 0.0588484 | 0.00153801 | 2(Loss) | true |
