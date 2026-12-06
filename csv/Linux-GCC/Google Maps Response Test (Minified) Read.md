
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2012.49 | 0.112351 | 563.531ms | 11812 | 4890 | 193395 | 5597.45 | 0.154711 | 1.22453 | 1(Win) | true |
| Jsonifier (two-stage) | 1921.25 | 0.0725371 | 594.012ms | 11812 | 40 | 723.538 | 5863.27 | 0.190957 | 1.28315 | 2(Loss) | true |
| Glaze | 1716.59 | 0.0984177 | 711.141ms | 11812 | 4890 | 203971 | 6562.3 | 0.0494 | 1.43662 | 3(Loss) | true |
| simdjson (reflection) | 1542.06 | 0.104608 | 736.226ms | 11812 | 4890 | 285550 | 7305.05 | 0.00289878 | 1.59985 | 4(Loss) | true |
| simdjson (ondemand) | 1230.65 | 0.0934022 | 919.971ms | 11812 | 4890 | 357439 | 9153.55 | 0.214193 | 2.00607 | 5(Loss) | true |
