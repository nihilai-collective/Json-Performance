
----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 33123.4 | 0.0488436 | 655.277ms | 213963 | 30 | 271.609 | 6160.33 | 0.0535398 | 0.0744283 | 1(Win) | true |
| Glaze | 3748.64 | 0.153391 | 5456.79ms | 213963 | 320 | 2.2309e+06 | 54433.4 | 0.0615626 | 0.66012 | 2(Loss) | true |
| simdjson (reflection) | 493.521 | 0.297446 | 5247.76ms | 213963 | 160 | 2.41993e+08 | 413460 | 0.554829 | 5.01596 | 3(Loss) | true |
