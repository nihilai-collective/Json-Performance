
----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5385.76 | 1.0592 | 272.678ms | 14795 | 1280 | 985610 | 2619.8 | 2.68202 | 1(Win) | true |
| Glaze | 2978.09 | 0.337854 | 475.124ms | 14795 | 2560 | 655920 | 4737.8 | 0.641516 | 2(Loss) | true |
| simdjson (reflection) | 280.262 | 0.893328 | 4971.94ms | 14795 | 640 | 1.29451e+08 | 50344.4 | 1.07369 | 3(Loss) | true |
