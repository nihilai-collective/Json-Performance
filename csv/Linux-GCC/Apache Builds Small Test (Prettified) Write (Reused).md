
----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15801.5 | 0.0798167 | 24.6029ms | 3643 | 1280 | 39.4204 | 219.868 | 0.223002 | 0.137914 | 1(Win) | true |
| Glaze | 4792.95 | 0.0375452 | 76.5025ms | 3682 | 640 | 48.4229 | 732.623 | 0.0108758 | 0.498053 | 2(Loss) | true |
| simdjson (reflection) | 595.598 | 0.426551 | 592.758ms | 3643 | 320 | 198108 | 5833.19 | 0.143244 | 4.13836 | 3(Loss) | true |
