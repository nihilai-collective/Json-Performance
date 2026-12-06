
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2154.29 | 0.171921 | 92.8855ms | 1691 | 4890 | 8099.34 | 748.584 | 0.178631 | 1(Win) | true |
| Jsonifier (two-stage) | 1873.23 | 0.271736 | 113.576ms | 1691 | 80 | 437.813 | 860.9 | 0.0581125 | 2(Loss) | true |
| Glaze | 1791.67 | 0.213919 | 106.988ms | 1691 | 2560 | 9491 | 900.092 | 0.0859592 | 3(Loss) | true |
| simdjson (ondemand) | 1269.85 | 0.129431 | 142.621ms | 1691 | 4890 | 13212 | 1269.96 | 0.00550329 | 4(Loss) | true |
