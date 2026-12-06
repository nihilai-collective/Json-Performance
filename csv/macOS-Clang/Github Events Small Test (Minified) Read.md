
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1609.52 | 0.0941624 | 102.322ms | 1691 | 320 | 284.838 | 1001.95 | 0.0124772 | 1(Win) | true |
| Jsonifier (two-stage) | 1404.41 | 0.0548341 | 117.883ms | 1691 | 1280 | 507.468 | 1148.28 | 0.172718 | 2(Loss) | true |
| Glaze | 1288.58 | 0.235959 | 137.011ms | 1691 | 160 | 1395.26 | 1251.5 | 1.56115 | 3(Loss) | true |
| simdjson (ondemand) | 1010.2 | 0.195812 | 164.676ms | 1691 | 4890 | 47781.3 | 1596.38 | 0.0743497 | 4(Loss) | true |
