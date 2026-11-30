
----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10447.8 | 0.201741 | 739.499ms | 2632 | 2560 | 601.385 | 240.249 | 0.499092 | 0.570624 | 1.93047 | 0.300152 | 0.000381275 | 2.98312e-05 | 6.67862e-06 | 1(Win) | true |
| simdjson (reflection) | 7467.6 | 0.157935 | 749.742ms | 2632 | 320 | 90.181 | 336.128 | 0.278757 | 0.770614 | 2.71695 | 0.448328 | 0.000379939 | 2.96828e-05 | 7.12386e-06 | 2(Loss) | true |
| Glaze | 4526.61 | 0.152321 | 773.665ms | 2632 | 2560 | 1826.36 | 554.514 | 0.0145841 | 1.2052 | 4.0984 | 0.674393 | 0.000382165 | 5.22416e-05 | 1.79581e-05 | 3(Loss) | true |
