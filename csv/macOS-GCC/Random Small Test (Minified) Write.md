
----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12001 | 9.6386 | 51.124ms | 5094 | 160 | 243573 | 404.8 | 0.396825 | 1(Win) | true |
| simdjson (reflection) | 7730.77 | 2.34253 | 64.4009ms | 5094 | 2560 | 554732 | 628.4 | 3.01639 | 2(Loss) | true |
| Glaze | 1881.73 | 0.333997 | 258.304ms | 5094 | 4890 | 363577 | 2581.67 | 0.521208 | 3(Loss) | true |
