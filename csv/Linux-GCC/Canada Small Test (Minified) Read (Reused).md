
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1061.27 | 0.114369 | 500.101ms | 4630 | 4890 | 110723 | 4160.59 | 0.0706298 | 2.31741 | 1(Win) | true |
| Jsonifier (two-stage) | 881.373 | 0.44555 | 589.332ms | 4630 | 2560 | 1.27549e+06 | 5009.81 | 0.0211895 | 2.79271 | 2(Loss) | true |
| Glaze | 815.386 | 0.400103 | 633.175ms | 4630 | 640 | 300442 | 5415.24 | 0.000288537 | 3.02107 | 3(Loss) | true |
| simdjson (reflection) | 761.864 | 0.181584 | 685.44ms | 4630 | 30 | 3322.64 | 5795.67 | 0.369451 | 3.23415 | 4(Loss) | true |
| simdjson (ondemand) | 752.422 | 0.119275 | 696.939ms | 4630 | 40 | 1959.73 | 5868.4 | 0.223863 | 3.27401 | 5(Loss) | true |
