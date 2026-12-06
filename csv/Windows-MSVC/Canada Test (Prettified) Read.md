
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1114.68 | 1.15524 | 6884.48ms | 5373214 | 80 | 2.25634e+11 | 4.59711e+06 | 0.402134 | 2.22107 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1112.47 | 1.05968 | 6822.11ms | 5373214 | 80 | 1.90605e+11 | 4.60625e+06 | 1.66148 | 2.2255 | 1(Tie) | true |
| simdjson (ondemand) | 427.607 | 1.01948 | 8316.75ms | 5373214 | 30 | 4.47773e+11 | 1.19836e+07 | 0.69849 | 5.78996 | 3(Loss) | true |
| Glaze | 371.671 | 0.289259 | 9608.87ms | 5373214 | 40 | 6.3619e+10 | 1.37872e+07 | 0.711079 | 6.66129 | 4(Loss) | true |
