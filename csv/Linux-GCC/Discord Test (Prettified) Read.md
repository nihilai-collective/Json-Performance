
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2776.93 | 0.0934158 | 2919.21ms | 83958 | 4890 | 3.54768e+06 | 28833.5 | 0.834667 | 0.89074 | 1(Win) | true |
| Jsonifier (two-stage) | 2663.98 | 0.146415 | 3026.08ms | 83958 | 1280 | 2.47882e+06 | 30056 | 0.12081 | 0.928501 | 2(Loss) | true |
| simdjson (reflection) | 2394.83 | 0.0605101 | 3357.83ms | 83958 | 4890 | 2.00142e+06 | 33433.9 | 0.140196 | 1.03299 | 3(Loss) | true |
| simdjson (ondemand) | 2132.9 | 0.334335 | 3837.64ms | 83958 | 40 | 630100 | 37539.8 | 0.00714847 | 1.15995 | 4(Loss) | true |
| Glaze | 1930.99 | 0.14758 | 4193.72ms | 83958 | 320 | 1.19832e+06 | 41465.1 | 0.117047 | 1.28129 | 5(Loss) | true |
