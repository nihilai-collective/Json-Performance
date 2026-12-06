
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2642.7 | 0.0751207 | 229.001ms | 5094 | 80 | 152.556 | 1838.28 | 0.0952887 | 0.923859 | 1(Win) | true |
| Jsonifier (two-stage) | 2342.73 | 0.0757034 | 255.491ms | 5094 | 320 | 788.596 | 2073.66 | 0.000904192 | 1.0435 | 2(Loss) | true |
| simdjson (ondemand) | 1560.28 | 0.147125 | 398.663ms | 5094 | 80 | 1678.73 | 3113.56 | 0.0060224 | 1.57324 | 3(Loss) | true |
| simdjson (reflection) | 1524.62 | 0.0556919 | 396.171ms | 5094 | 160 | 503.844 | 3186.37 | 0.0570465 | 1.61068 | 4(Loss) | true |
| Glaze | 1484.75 | 0.138863 | 372.992ms | 5094 | 30 | 619.306 | 3271.93 | 0.173491 | 1.65453 | 5(Loss) | true |
