
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2833.04 | 0.0890172 | 249.415ms | 6701 | 30 | 120.961 | 2255.73 | 0.235877 | 0.863418 | 1(Win) | true |
| Jsonifier (two-stage) | 2592.07 | 0.143201 | 276.793ms | 6701 | 4890 | 60951.7 | 2465.43 | 0.152642 | 0.944219 | 2(Loss) | true |
| simdjson (reflection) | 2372.49 | 0.0582939 | 298.374ms | 6701 | 160 | 394.49 | 2693.61 | 0.0575767 | 1.03301 | 3(Loss) | true |
| Glaze | 2240.69 | 0.11109 | 302.488ms | 6701 | 40 | 401.536 | 2852.05 | 0.16917 | 1.09406 | 4(Loss) | true |
| simdjson (ondemand) | 1962.48 | 0.0358152 | 344.617ms | 6701 | 160 | 217.634 | 3256.38 | 0.868932 | 1.25036 | 5(Loss) | true |
