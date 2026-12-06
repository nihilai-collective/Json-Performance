
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1569.02 | 0.244085 | 128.768ms | 1691 | 320 | 2014.01 | 1027.81 | 0.0912964 | 1.53419 | 1(Win) | true |
| Glaze | 1346.69 | 0.160694 | 147.398ms | 1691 | 320 | 1184.95 | 1197.5 | 0 | 1.79584 | 2(Loss) | true |
| Jsonifier (two-stage) | 1275.56 | 0.31315 | 158.721ms | 1691 | 4890 | 76647.3 | 1264.27 | 0.0445585 | 1.8895 | 3(Loss) | true |
| simdjson (ondemand) | 770.802 | 0.114955 | 236.987ms | 1691 | 320 | 1851 | 2092.19 | 0.254567 | 3.167 | 4(Loss) | true |
