
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2462.93 | 0.0454761 | 185.721ms | 4669 | 160 | 108.151 | 1807.89 | 0.0670223 | 0.98988 | 1(Win) | true |
| Jsonifier (two-stage) | 1952.02 | 0.206229 | 230.483ms | 4669 | 2560 | 56652.5 | 2281.07 | 0.0125368 | 1.25304 | 2(Loss) | true |
| Glaze | 1586.91 | 0.105049 | 286.608ms | 4669 | 30 | 260.645 | 2805.9 | 0.013066 | 1.54452 | 3(Loss) | true |
| simdjson (reflection) | 1525.2 | 0.132852 | 296.447ms | 4669 | 30 | 451.289 | 2919.43 | 0.0547751 | 1.60729 | 4(Loss) | true |
| simdjson (ondemand) | 1029.55 | 0.153215 | 433.019ms | 4669 | 30 | 1317.27 | 4324.9 | 0.206898 | 2.38949 | 5(Loss) | true |
