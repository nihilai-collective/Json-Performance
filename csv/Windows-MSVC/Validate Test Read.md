
----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3034.53 | 0.0702799 | 5073.38ms | 631514 | 1280 | 2.49033e+07 | 198469 | 0.289507 | 1.00147 | 1(Win) | true |
| Glaze | 2401.84 | 0.0532169 | 6419.81ms | 631514 | 1280 | 2.27923e+07 | 250749 | 0.0210663 | 1.2653 | 2(Loss) | true |
