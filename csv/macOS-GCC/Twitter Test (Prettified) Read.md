
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2129.02 | 0.130631 | 7614.66ms | 631514 | 320 | 4.36969e+07 | 282881 | 0.270241 | 1(Win) | true |
| Jsonifier | 2074.3 | 0.604278 | 7306.84ms | 631514 | 160 | 4.92509e+08 | 290342 | 0.304012 | 2(Loss) | true |
| Glaze | 1784.67 | 1.5941 | 8567.24ms | 631514 | 80 | 2.3151e+09 | 337462 | 3.07796 | 3(Loss) | true |
| simdjson (reflection) | 1704.46 | 0.395388 | 10090.5ms | 631514 | 320 | 6.24582e+08 | 353343 | 0.145793 | 4(Loss) | true |
| simdjson (ondemand) | 1360.52 | 0.170906 | 6066.67ms | 631514 | 30 | 1.71708e+07 | 442667 | 0.4567 | 5(Loss) | true |
