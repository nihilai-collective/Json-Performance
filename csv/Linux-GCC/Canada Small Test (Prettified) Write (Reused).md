
----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 5471.49 | 0.10164 | 974.989ms | 14795 | 320 | 2198.36 | 2578.75 | 0.186605 | 0.956422 | 3.11693 | 0.275904 | 0.000475667 | 6.97026e-06 | 0 | 1(Win) | true |
| Glaze | 4044.54 | 0.0476118 | 1067.79ms | 14795 | 4890 | 13490.5 | 3488.56 | 0.0207216 | 1.28631 | 4.33721 | 0.47462 | 0.000131449 | 3.62694e-05 | 2.05259e-05 | 2(Loss) | true |
| simdjson (reflection) | 469.771 | 0.0683338 | 3737.72ms | 14795 | 4890 | 2.05986e+06 | 30035.1 | 0.00108744 | 10.8926 | 37.7201 | 5.23691 | 0.00475943 | 7.24834e-05 | 3.96282e-05 | 3(Loss) | true |
