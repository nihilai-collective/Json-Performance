
----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27790.5 | 0.0672001 | 492.554ms | 136037 | 40 | 393.661 | 4668.32 | 0.0276764 | 0.088543 | 1(Win) | true |
| Glaze | 6541.16 | 0.239802 | 2008.75ms | 136076 | 1280 | 2.89713e+06 | 19839.3 | 0.750325 | 0.377992 | 2(Loss) | true |
| simdjson (reflection) | 617.351 | 0.164638 | 5561.14ms | 136037 | 80 | 9.57632e+06 | 210148 | 0.304041 | 4.00959 | 3(Loss) | true |
