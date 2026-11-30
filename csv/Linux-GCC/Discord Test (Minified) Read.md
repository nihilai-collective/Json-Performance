
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2663.89 | 0.0778556 | 2776.64ms | 56369 | 160 | 39495.5 | 20180.1 | 0.0179909 | 1.90049 | 8.63798 | 1.73746 | 0.00190098 | 1.71859e-05 | 1.03115e-05 | 1(Win) | true |
| Glaze | 2006.57 | 0.027432 | 3418.13ms | 56369 | 4890 | 264116 | 26790.8 | 0.257712 | 2.50924 | 11.2531 | 2.284 | 0.00418371 | 5.51616e-05 | 3.41346e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1847.99 | 0.0947106 | 3647.13ms | 56369 | 80 | 60725.5 | 29089.9 | 0.0363396 | 2.73716 | 12.6223 | 2.21794 | 0.00335446 | 6.65259e-06 | 1.10877e-06 | 3(Loss) | true |
| simdjson (reflection) | 1597.53 | 0.0608633 | 4112.82ms | 56369 | 640 | 268456 | 33650.5 | 0.126602 | 3.13989 | 13.6415 | 2.32082 | 0.00318282 | 2.66104e-05 | 1.51346e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1342.59 | 0.176812 | 4769.72ms | 56369 | 30 | 150363 | 40040.3 | 0.102209 | 3.77031 | 14.9169 | 2.72591 | 0.00916993 | 1.36009e-05 | 8.87012e-06 | 5(Loss) | true |
