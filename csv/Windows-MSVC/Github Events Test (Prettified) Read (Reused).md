
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 1519.74 | 0.33656 | 4995.26ms | 65103 | 160 | 3.02489e+06 | 40853.8 | 0.247223 | 1.62771 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1515.75 | 0.387542 | 4942.72ms | 65103 | 320 | 8.0637e+06 | 40961.2 | 0.0198319 | 1.63207 | 1(Tie) | true |
| Glaze | 1372.99 | 0.15625 | 5450.5ms | 65103 | 1280 | 6.39023e+06 | 45220.4 | 0.260368 | 1.80196 | 3(Loss) | true |
| simdjson (ondemand) | 931.34 | 0.193715 | 7596.19ms | 65103 | 640 | 1.06731e+07 | 66664.2 | 0.188565 | 2.65709 | 4(Loss) | true |
