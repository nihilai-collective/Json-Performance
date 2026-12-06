
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1400.26 | 0.330278 | 321.859ms | 4669 | 2560 | 282379 | 3179.92 | 0.00736992 | 1.7507 | 1(Win) | true |
| Jsonifier (two-stage) | 1010.24 | 0.244997 | 451.459ms | 4669 | 2560 | 298512 | 4407.58 | 0.284563 | 2.43352 | 2(Loss) | true |
| Glaze | 831.698 | 0.35501 | 550.769ms | 4669 | 320 | 115597 | 5353.75 | 0.0816517 | 2.9593 | 3(Loss) | true |
| simdjson (ondemand) | 729.282 | 0.218104 | 619.908ms | 4669 | 4890 | 867148 | 6105.6 | 0.0924979 | 3.37808 | 4(Loss) | true |
