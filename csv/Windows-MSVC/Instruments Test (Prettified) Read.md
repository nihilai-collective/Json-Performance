
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1735.4 | 0.370929 | 5276.19ms | 183677 | 160 | 2.24292e+07 | 100938 | 0.498444 | 1.42614 | 1(Win) | true |
| Jsonifier | 1685.69 | 0.547001 | 5223.82ms | 183677 | 40 | 1.29239e+07 | 103915 | 0.14574 | 1.46818 | 2(Loss) | true |
| simdjson (ondemand) | 1264.85 | 0.110704 | 7024.78ms | 183677 | 1280 | 3.00861e+07 | 138489 | 0.154051 | 1.95686 | 3(Loss) | true |
| Glaze | 1236.81 | 0.215753 | 7186.3ms | 183677 | 2560 | 2.39033e+08 | 141629 | 0.398603 | 2.00124 | 4(Loss) | true |
