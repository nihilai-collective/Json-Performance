
----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12956.5 | 2.37194 | 29.676ms | 3643 | 4890 | 197814 | 268.146 | 0.760324 | 1(Win) | true |
| Glaze | 4693.17 | 1.70754 | 77.719ms | 3682 | 1280 | 208923 | 748.2 | 0.889968 | 2(Loss) | true |
| simdjson (reflection) | 357.803 | 0.127264 | 976.976ms | 3643 | 2560 | 390916 | 9709.9 | 0.216833 | 3(Loss) | true |
