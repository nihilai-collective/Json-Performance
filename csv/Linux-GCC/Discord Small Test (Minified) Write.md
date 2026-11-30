
----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10527.7 | 0.0900492 | 763.264ms | 4857 | 1280 | 200.926 | 439.98 | 0.0214807 | 0.53295 | 1.65061 | 0.270743 | 0.00020621 | 3.34569e-05 | 3.86041e-06 | 1(Win) | true |
| simdjson (reflection) | 8131.34 | 0.142376 | 775.643ms | 4857 | 4890 | 3216.59 | 569.647 | 0.209031 | 0.675639 | 2.05209 | 0.325304 | 0.000205888 | 0.000119491 | 7.01873e-05 | 2(Loss) | true |
| Glaze | 4153.15 | 0.110679 | 831.717ms | 4857 | 2560 | 3900.79 | 1115.3 | 0.0388969 | 1.28299 | 3.7099 | 0.606547 | 0.000260578 | 6.44206e-05 | 1.96237e-05 | 3(Loss) | true |
