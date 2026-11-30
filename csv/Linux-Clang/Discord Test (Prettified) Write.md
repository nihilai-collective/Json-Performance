
----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14997.9 | 0.0510754 | 1355.34ms | 94370 | 4890 | 45934.7 | 6000.73 | 0.605466 | 0.33624 | 1.32413 | 0.227774 | 0.000234863 | 8.57045e-06 | 3.92009e-06 | 1(Win) | true |
| Glaze | 4290.06 | 0.100091 | 2870.1ms | 94370 | 1280 | 564341 | 20978.3 | 0.147847 | 1.17933 | 4.178 | 0.678182 | 0.00148219 | 9.33824e-06 | 3.31143e-06 | 2(Loss) | true |
