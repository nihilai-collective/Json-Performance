
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1730.89 | 0.124266 | 117.574ms | 1691 | 4890 | 6554.9 | 931.697 | 0.537228 | 1.71941 | 1(Win) | true |
| Glaze | 1708.87 | 0.134316 | 116.916ms | 1691 | 4890 | 7856.62 | 943.701 | 0.15653 | 1.74389 | 2(Loss) | true |
| Jsonifier (two-stage) | 1351.39 | 0.388161 | 148.589ms | 1691 | 30 | 643.678 | 1193.33 | 0.280112 | 2.22358 | 3(Loss) | true |
| simdjson (ondemand) | 877.637 | 0.333776 | 211.533ms | 1691 | 4890 | 183940 | 1837.51 | 0.089644 | 3.42287 | 4(Loss) | true |
