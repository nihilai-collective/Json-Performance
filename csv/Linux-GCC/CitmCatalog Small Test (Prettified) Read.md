
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2558.33 | 0.0779425 | 935.947ms | 5839 | 2560 | 7368.03 | 2176.61 | 0.0222487 | 2.04028 | 7.84912 | 1.48433 | 0.000601492 | 2.99709e-05 | 1.11053e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2375.45 | 0.0589637 | 957.647ms | 5839 | 2560 | 4890.95 | 2344.19 | 0.168251 | 2.19546 | 8.52869 | 1.41343 | 0.000710136 | 2.62914e-05 | 7.22512e-06 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 2134.39 | 0.144302 | 986.873ms | 5839 | 80 | 1133.87 | 2608.95 | 0.00862342 | 2.45099 | 9.08221 | 1.48039 | 0.000952646 | 3.8534e-05 | 2.14078e-06 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 2127.05 | 0.118645 | 985.439ms | 5839 | 640 | 6174.41 | 2617.94 | 0.0239391 | 2.45969 | 9.23463 | 1.53708 | 0.00129731 | 2.48865e-05 | 3.47876e-06 | 3(Tie) | true |
| Glaze | 1792.12 | 0.0908488 | 1032.77ms | 5839 | 80 | 637.486 | 3107.21 | 0.209225 | 2.912 | 11.2009 | 2.14044 | 0.00198022 | 2.35486e-05 | 0 | 5(Loss) | true |
