
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 839.939 | 0.137188 | 536.944ms | 4604 | 40 | 2057.17 | 5227.43 | 0.0103609 | 2.93218 | 1(Win) | true |
| Jsonifier (two-stage) | 695.924 | 0.240044 | 635.602ms | 4604 | 1280 | 293588 | 6309.19 | 0.173523 | 3.54088 | 2(Loss) | true |
| Glaze | 608.537 | 0.188483 | 722.943ms | 4604 | 2560 | 473456 | 7215.2 | 0.0390387 | 4.05237 | 3(Loss) | true |
| simdjson (ondemand) | 503.84 | 0.182762 | 883.599ms | 4604 | 1280 | 324689 | 8714.51 | 0.237775 | 4.89831 | 4(Loss) | true |
