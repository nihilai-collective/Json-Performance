
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1563.78 | 0.153814 | 4820.05ms | 65103 | 2560 | 9.54725e+06 | 39703.1 | 0.394804 | 1.58192 | 1(Win) | true |
| Glaze | 1430.29 | 0.612564 | 5201.49ms | 65103 | 80 | 5.6565e+06 | 43408.8 | 0.55887 | 1.72958 | 2(Loss) | true |
| Jsonifier (two-stage) | 1409.84 | 0.308774 | 5190.37ms | 65103 | 640 | 1.18337e+07 | 44038.3 | 0.00816118 | 1.75469 | 3(Loss) | true |
| simdjson (ondemand) | 907.254 | 0.308936 | 7716.38ms | 65103 | 320 | 1.43032e+07 | 68434.1 | 0.458641 | 2.72769 | 4(Loss) | true |
