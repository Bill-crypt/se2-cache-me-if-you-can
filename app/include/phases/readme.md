### Brush (Phases that will move the portal and use the brushes):
- PRE_WASH
- MAIN_WASH
- (WHEEL_WASH) <-- "special" brush phase (different behavior than others)
- POLISH (more slowly -> change interpolation | (also uses 100% of his fluid))

### Only Portal (Phases that only move the portal without using any brushes):
- DRYING ("special" cuz it needs the fan to move along the contour of the vehicle while the others only use liquid which is sprayed from the nozzles)
- ACTIVE_FOAM
- RINSE
- INSECT_REPELLENT (Rinse with other fluid (100% of it))
- FOAM_WAX (Rinse with other fluid (100% of it))

### Only time-based (Uses nothing portal related and runs for a certain time):
- UNDERBODY_WASH
