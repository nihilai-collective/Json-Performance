
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2203.56 | 0.208548 | 954.148ms | 18245 | 1280 | 347103 | 7896.2 | 0.139502 | 1(Win) | true |
| simdjson (reflection) | 2127.34 | 0.0896632 | 952.063ms | 18245 | 4890 | 262997 | 8179.12 | 0.0700011 | 2(Loss) | true |
| Jsonifier | 2039.15 | 0.150556 | 992.226ms | 18245 | 4890 | 807044 | 8532.86 | 0.159572 | 3(Loss) | true |
| simdjson (ondemand) | 1582.66 | 0.176404 | 1246.11ms | 18245 | 640 | 240718 | 10994 | 0.0618137 | 4(Loss) | true |
| Glaze | 1492.42 | 0.0885674 | 1309.71ms | 18245 | 4890 | 521390 | 11658.8 | 0.305287 | 5(Loss) | true |
