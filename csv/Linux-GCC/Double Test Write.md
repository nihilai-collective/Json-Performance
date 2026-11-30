
----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 407.264 | 0.047308 | 1197.36ms | 1997 | 1280 | 6264.48 | 4676.3 | 0.0669379 | 12.5658 | 55.1587 | 9.93591 | 0.0167971 | 0.000120884 | 7.43302e-06 | 1(Win) | true |
| simdjson (reflection) | 398.614 | 0.0269183 | 1205.64ms | 1997 | 2560 | 4234.34 | 4777.77 | 0.0395788 | 12.784 | 58.7156 | 10.5053 | 0.00501181 | 0.000114429 | 6.25939e-06 | 2(Loss) | true |
| Glaze | 289.043 | 0.0703909 | 1318.2ms | 1798 | 2560 | 44640.2 | 5932.35 | 0.536254 | 17.5945 | 71.0762 | 12.5873 | 0.0208802 | 0.000267876 | 9.68959e-05 | 3(Loss) | true |
