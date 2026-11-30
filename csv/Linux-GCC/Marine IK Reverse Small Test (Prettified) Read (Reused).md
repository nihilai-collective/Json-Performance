
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2809.67 | 0.0660087 | 719.164ms | 18245 | 40 | 668.404 | 6192.82 | 0.295301 | 0.877114 | 1(Win) | true |
| Jsonifier | 2607.03 | 0.118114 | 750.186ms | 18245 | 4890 | 303887 | 6674.18 | 0.575163 | 0.94557 | 2(Loss) | true |
| simdjson (reflection) | 2478.61 | 0.183168 | 823.614ms | 18245 | 640 | 105816 | 7019.98 | 0.0228314 | 0.994933 | 3(Loss) | true |
| Glaze | 1890.68 | 0.325471 | 1018.82ms | 18245 | 320 | 287096 | 9202.94 | 0.470418 | 1.30559 | 4(Loss) | true |
| simdjson (ondemand) | 1850.53 | 0.113504 | 1044.63ms | 18245 | 80 | 9111.89 | 9402.59 | 0.359904 | 1.33395 | 5(Loss) | true |
