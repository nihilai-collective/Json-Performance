
----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11642.9 | 6.08949 | 36.9469ms | 3643 | 640 | 211320 | 298.4 | 0.533333 | 1(Win) | true |
| Glaze | 3992.49 | 0.851719 | 93.2168ms | 3682 | 4890 | 274399 | 879.509 | 0.0898327 | 2(Loss) | true |
| simdjson (reflection) | 299.219 | 0.645061 | 1158.8ms | 3643 | 1280 | 7.18043e+06 | 11611 | 2.29595 | 3(Loss) | true |
