
----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9105.74 | 0.141043 | 6186.46ms | 2251027 | 40 | 4.42279e+06 | 235758 | 0.0845563 | 0.555763 | 3.01598 | 0.407758 | 0.00224893 | 0.0497149 | 8.21847e-07 | 1(Win) | true |
| simdjson (ondemand) | 7620.65 | 0.0211574 | 7407.13ms | 2251027 | 1280 | 4.54688e+06 | 281701 | 0.0580467 | 0.663226 | 3.5174 | 0.393454 | 0.00182063 | 0.0487916 | 9.49914e-07 | 2(Loss) | true |
