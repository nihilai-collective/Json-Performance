
----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 9798.03 | 2.92112 | 21.9139ms | 1996 | 4890 | 157489 | 194.277 | 0.975728 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 9313.65 | 2.83222 | 22.901ms | 1996 | 4890 | 163849 | 204.381 | 0.544435 | 1(Tie) | true |
| Glaze | 2911.63 | 1.04909 | 68.4559ms | 1996 | 4890 | 230031 | 653.769 | 0.446398 | 3(Loss) | true |
