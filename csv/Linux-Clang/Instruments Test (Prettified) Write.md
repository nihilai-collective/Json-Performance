
----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 19113 | 0.0558998 | 1812.89ms | 213963 | 4890 | 174161 | 10676.1 | 0.0707547 | 0.264453 | 1.21658 | 0.20705 | 0.000200681 | 4.05532e-06 | 1.94308e-06 | 1(Win) | true |
| Glaze | 4878.06 | 0.0473275 | 4945.95ms | 213963 | 4890 | 1.91654e+06 | 41830.3 | 0.302437 | 1.02964 | 3.63902 | 0.59779 | 0.000662711 | 9.25279e-06 | 4.75303e-06 | 2(Loss) | true |
