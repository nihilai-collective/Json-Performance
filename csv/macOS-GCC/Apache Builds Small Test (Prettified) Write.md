
----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11276.7 | 2.23836 | 33.1238ms | 3643 | 4890 | 232553 | 308.09 | 0.847784 | 1(Win) | true |
| Glaze | 4091.61 | 0.624427 | 88.4951ms | 3682 | 4890 | 140427 | 858.202 | 0.175329 | 2(Loss) | true |
| simdjson (reflection) | 373.895 | 0.0985028 | 948.588ms | 3643 | 4890 | 409662 | 9292.01 | 0.341397 | 3(Loss) | true |
