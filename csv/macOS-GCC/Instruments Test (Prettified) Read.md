
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2959.58 | 0.0851281 | 6112.79ms | 183677 | 1280 | 3.24942e+06 | 59186.8 | 0.0642448 | 1(Win) | true |
| Jsonifier (two-stage) | 2201.51 | 0.227466 | 7954.5ms | 183677 | 2560 | 8.38575e+07 | 79567.4 | 0.516432 | 2(Loss) | true |
| Glaze | 2098.07 | 0.0529054 | 8543.91ms | 183677 | 4890 | 9.54066e+06 | 83490 | 0.0404332 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1859.28 | 0.211059 | 9247.62ms | 183677 | 1280 | 5.061e+07 | 94212.8 | 0.186886 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1852.64 | 0.172897 | 5633.01ms | 183677 | 160 | 4.27582e+06 | 94550.4 | 0.0405968 | 4(Tie) | true |
