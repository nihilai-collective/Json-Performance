
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1625.3 | 0.180118 | 187.493ms | 2632 | 320 | 2476.1 | 1544.38 | 0.0808734 | 1.49167 | 1(Win) | true |
| Jsonifier (two-stage) | 1423.65 | 0.222763 | 211.617ms | 2632 | 160 | 2468.16 | 1763.12 | 0.035461 | 1.7111 | 2(Loss) | true |
| Glaze | 1356.8 | 0.501879 | 217.575ms | 2632 | 30 | 2586.21 | 1850 | 0.180505 | 1.78898 | 3(Loss) | true |
| simdjson (ondemand) | 1055.26 | 0.28893 | 278.98ms | 2632 | 2560 | 120915 | 2378.63 | 0.103567 | 2.31722 | 4(Loss) | true |
