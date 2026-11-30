
----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2516.27 | 0.0470783 | 191.183ms | 4918 | 160 | 123.204 | 1863.94 | 0.0536787 | 0.96956 | 1(Win) | true |
| simdjson (reflection) | 1452.57 | 0.0640025 | 328.241ms | 4918 | 30 | 128.12 | 3228.87 | 0.132316 | 1.68945 | 2(Loss) | true |
| Glaze | 1078.81 | 0.0414108 | 416.289ms | 4604 | 160 | 454.496 | 4069.97 | 0.136638 | 2.27909 | 3(Loss) | true |
