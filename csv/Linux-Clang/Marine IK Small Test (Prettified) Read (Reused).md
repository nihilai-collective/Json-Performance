
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3238.73 | 0.126107 | 621.196ms | 18245 | 4890 | 224453 | 5372.41 | 0.283595 | 0.760664 | 1(Win) | true |
| Jsonifier | 2778.46 | 0.0563934 | 755.042ms | 18245 | 80 | 997.759 | 6262.39 | 0.522811 | 0.887107 | 2(Loss) | true |
| simdjson (ondemand) | 2066.42 | 0.082336 | 989.211ms | 18245 | 40 | 1922.61 | 8420.27 | 0.33369 | 1.19411 | 3(Loss) | true |
| Glaze | 1990.37 | 0.0769304 | 964.939ms | 18245 | 30 | 1356.86 | 8741.97 | 0.21801 | 1.24031 | 4(Loss) | true |
