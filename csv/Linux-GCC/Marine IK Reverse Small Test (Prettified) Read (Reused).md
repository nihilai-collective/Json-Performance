
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2839.78 | 0.106584 | 703.06ms | 18245 | 30 | 1279.45 | 6127.17 | 0.213346 | 0.867801 | 1(Win) | true |
| Jsonifier | 2597.91 | 0.0777236 | 776.954ms | 18245 | 40 | 1083.94 | 6697.6 | 0.226433 | 0.949216 | 2(Loss) | true |
| simdjson (reflection) | 2492.77 | 0.199485 | 780.269ms | 18245 | 1280 | 248172 | 6980.11 | 0.142981 | 0.989347 | 3(Loss) | true |
| simdjson (ondemand) | 2143.72 | 0.359393 | 930.126ms | 18245 | 30 | 25527.8 | 8116.63 | 0.113219 | 1.15133 | 4(Loss) | true |
| Glaze | 1932.85 | 0.197192 | 970.884ms | 18245 | 640 | 201674 | 9002.15 | 0.259464 | 1.27711 | 5(Loss) | true |
