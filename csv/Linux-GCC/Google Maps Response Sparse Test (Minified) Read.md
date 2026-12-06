
----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2742.55 | 0.0366649 | 1130.05ms | 11812 | 4890 | 11090.4 | 4107.42 | 0.15691 | 1.87183 | 9.34033 | 1.64367 | 0.00222601 | 2.0256e-05 | 4.65715e-06 | 1(Win) | true |
| simdjson (ondemand) | 2111.21 | 0.0558091 | 1259.16ms | 11812 | 640 | 5675.08 | 5335.7 | 0.0263486 | 2.45792 | 11.0853 | 1.87403 | 0.00288623 | 1.49477e-05 | 3.4393e-06 | 2(Loss) | true |
