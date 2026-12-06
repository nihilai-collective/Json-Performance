
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1191.51 | 0.193212 | 461.963ms | 4604 | 40 | 2027.69 | 3685 | 0.10504 | 2.06278 | 1(Win) | true |
| Jsonifier (two-stage) | 961.752 | 0.143052 | 550.938ms | 4604 | 30 | 1279.54 | 4565.33 | 0.371557 | 2.55969 | 2(Loss) | true |
| Glaze | 701.441 | 0.1566 | 730.603ms | 4604 | 30 | 2882.67 | 6259.57 | 0.0623435 | 3.51407 | 3(Loss) | true |
| simdjson (ondemand) | 592.06 | 0.20096 | 857.574ms | 4604 | 30 | 6663.17 | 7416 | 0.0445182 | 4.16597 | 4(Loss) | true |
