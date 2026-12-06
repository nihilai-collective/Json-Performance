
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2684.29 | 0.822977 | 169.583ms | 4669 | 1280 | 238547 | 1658.8 | 0.432173 | 1(Win) | true |
| Jsonifier (two-stage) | 1852.82 | 0.421232 | 244.777ms | 4669 | 2560 | 262339 | 2403.2 | 0.0916285 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1354.06 | 0.652581 | 327.096ms | 4669 | 640 | 294726 | 3288.4 | 0.0364786 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1345.23 | 0.444834 | 335.332ms | 4669 | 1280 | 277499 | 3310 | 0.31519 | 3(Tie) | true |
| simdjson (ondemand) | 1142.07 | 0.203443 | 397.018ms | 4669 | 2560 | 161060 | 3898.8 | 0.0102606 | 5(Loss) | true |
