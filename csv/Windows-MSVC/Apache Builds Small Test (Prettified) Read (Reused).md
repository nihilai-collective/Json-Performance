
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2077.58 | 0.128454 | 183.336ms | 3370 | 4890 | 19308.4 | 1546.93 | 0.226444 | 1.44543 | 1(Win) | true |
| Glaze | 1959.59 | 0.144253 | 190.834ms | 3370 | 2560 | 14329 | 1640.08 | 0.0381225 | 1.53189 | 2(Loss) | true |
| Jsonifier (two-stage) | 1890.31 | 0.0858471 | 199.595ms | 3370 | 4890 | 10417.2 | 1700.18 | 0.2093 | 1.5906 | 3(Loss) | true |
| simdjson (ondemand) | 1509.75 | 0.239207 | 248.729ms | 3370 | 80 | 2074.37 | 2128.75 | 0.0587544 | 1.99597 | 4(Loss) | true |
