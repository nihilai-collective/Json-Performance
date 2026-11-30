
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1070.04 | 0.211466 | 5805.26ms | 65103 | 4890 | 7.36198e+07 | 58023.3 | 0.543563 | 2.31221 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 1064.33 | 0.38151 | 5918.76ms | 65103 | 160 | 7.92466e+06 | 58334.4 | 0.222275 | 2.325 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1054.26 | 0.985632 | 6084.07ms | 65103 | 320 | 1.07818e+08 | 58891.9 | 0.281502 | 2.3471 | 1(Tie) | true |
| simdjson (ondemand) | 737.748 | 0.477193 | 8362.85ms | 65103 | 80 | 1.29022e+07 | 84157.5 | 0.0593771 | 3.35453 | 4(Loss) | true |
