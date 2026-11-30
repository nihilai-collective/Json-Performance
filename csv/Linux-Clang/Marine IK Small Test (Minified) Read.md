
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 903.422 | 0.388338 | 492.123ms | 4604 | 1280 | 455953 | 4860.1 | 0.160586 | 2.72475 | 1(Win) | true |
| Jsonifier (two-stage) | 775.455 | 0.43839 | 578.026ms | 4604 | 320 | 197165 | 5662.12 | 0.0380413 | 3.17648 | 2(Loss) | true |
| Glaze | 611.917 | 0.234326 | 724.315ms | 4604 | 1280 | 361856 | 7175.35 | 0.25321 | 4.02992 | 3(Loss) | true |
| simdjson (ondemand) | 495.949 | 0.233324 | 882.137ms | 4604 | 4890 | 2.08652e+06 | 8853.16 | 0.190006 | 4.97641 | 4(Loss) | true |
