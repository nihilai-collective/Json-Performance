
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 898.516 | 0.132812 | 617.112ms | 4604 | 30 | 1263.62 | 4886.63 | 0.0545409 | 2.73928 | 1(Win) | true |
| Jsonifier (two-stage) | 825.215 | 0.112294 | 612.121ms | 4604 | 4890 | 174565 | 5320.69 | 0.305022 | 2.98478 | 2(Loss) | true |
| Glaze | 714.014 | 0.139252 | 694.018ms | 4604 | 4890 | 358569 | 6149.35 | 0.260843 | 3.45218 | 3(Loss) | true |
| simdjson (ondemand) | 586.418 | 0.306845 | 849.33ms | 4604 | 40 | 21113.2 | 7487.35 | 0.320622 | 4.20607 | 4(Loss) | true |
