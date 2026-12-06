
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2377.09 | 0.0972039 | 262.897ms | 6701 | 30 | 204.869 | 2688.4 | 0.200022 | 1.03104 | 1(Win) | true |
| Jsonifier (two-stage) | 2234.28 | 0.126344 | 286.224ms | 6701 | 30 | 391.771 | 2860.23 | 0.140045 | 1.09738 | 2(Loss) | true |
| simdjson (reflection) | 2171.25 | 0.14328 | 294.95ms | 6701 | 4890 | 86964.8 | 2943.27 | 0.0362444 | 1.12966 | 3(Loss) | true |
| Glaze | 1845.39 | 0.298103 | 348.555ms | 6701 | 1280 | 136410 | 3463 | 0.0929057 | 1.33112 | 4(Loss) | true |
| simdjson (ondemand) | 1705.41 | 0.162118 | 372.41ms | 6701 | 30 | 1107.15 | 3747.23 | 0.131826 | 1.44115 | 5(Loss) | true |
