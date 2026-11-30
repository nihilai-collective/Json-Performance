
----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4295.67 | 0.0881981 | 1074.29ms | 14795 | 4890 | 41038.9 | 3284.61 | 0.0506516 | 1.18518 | 3.79263 | 0.387834 | 0.000563295 | 2.54743e-05 | 1.14586e-05 | 1(Win) | true |
| Glaze | 3613.13 | 0.093728 | 1132.22ms | 14795 | 4890 | 65510.5 | 3905.09 | 0.155226 | 1.40868 | 4.43866 | 0.530652 | 0.00099691 | 2.43547e-05 | 7.45015e-06 | 2(Loss) | true |
