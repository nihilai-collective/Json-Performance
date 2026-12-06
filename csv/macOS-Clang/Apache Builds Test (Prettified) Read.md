
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1445.96 | 0.0632489 | 8319.46ms | 124597 | 4890 | 1.32105e+07 | 82177.4 | 0.0165776 | 1(Win) | true |
| Glaze | 1369.54 | 0.104554 | 8897.69ms | 124597 | 640 | 5.26661e+06 | 86762.7 | 0.0173942 | 2(Loss) | true |
| Jsonifier (two-stage) | 1354.82 | 0.0546696 | 8889.64ms | 124597 | 2560 | 5.88551e+06 | 87705.3 | 0.0789074 | 3(Loss) | true |
| simdjson (ondemand) | 1092.81 | 0.172976 | 5653.76ms | 124597 | 320 | 1.132e+07 | 108733 | 0.0502456 | 4(Loss) | true |
